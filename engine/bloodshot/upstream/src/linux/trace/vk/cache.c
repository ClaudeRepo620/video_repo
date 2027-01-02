// The driver owns the payload. Reject short, incompatible and damaged
// entries before passing any bytes back to vkCreatePipelineCache.
#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif
#include "internal.h"
#include <stdio.h>
#include <errno.h>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <wchar.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#endif

enum { PathSize=4096, MaxBlob=64*1024*1024 };
#ifdef _WIN32
typedef wchar_t PathChar;
static bool directory(const PathChar *path) {
  return CreateDirectoryW(path,NULL) || GetLastError()==ERROR_ALREADY_EXISTS;
}
#else
typedef char PathChar;
static bool directory(const PathChar *path) {
  return !mkdir(path,0700) || errno==EEXIST;
}
#endif

// The root uses the native path encoding. Only the suffix is ASCII.
static size_t append(PathChar *path,size_t n,const char *suffix) {
  while (*suffix) path[n++]=*suffix++;
  path[n]=0;
  return n;
}

static bool location(Vulkan *v,uint64_t hash,PathChar *path) {
  const char *disable=getenv("BLOODSHOT_NO_CACHE");
  if (disable && !strcmp(disable,"1")) return false;
#ifdef _WIN32
  size_t n=GetEnvironmentVariableW(L"LOCALAPPDATA",path,PathSize);
#else
  const char *root=getenv("XDG_CACHE_HOME"),*extra="";
  if (!root || *root!='/') { root=getenv("HOME"); extra="/.cache"; }
  if (!root || *root!='/') return false;
  size_t n=snprintf(path,PathSize,"%s%s",root,extra);
#endif
  if (!n || n>PathSize-160 || !directory(path)) return false;
  n=append(path,n,"/bloodshot");
  if (!directory(path)) return false;
  n=append(path,n,"/vk-pso");
  if (!directory(path)) return false;
  const VkPhysicalDeviceProperties *p=&v->properties;
  char file[96];
  int k=snprintf(file,sizeof file,"/%08x-%08x-%08x-",p->vendorID,p->deviceID,p->driverVersion);
  for (unsigned j=0;j<16;j++) k+=snprintf(file+k,sizeof file-k,"%02x",p->pipelineCacheUUID[j]);
  snprintf(file+k,sizeof file-k,"-%016llx.bin",(unsigned long long)hash);
  append(path,n,file);
  return true;
}

static bool valid(const Vulkan *v,const void *data,size_t size) {
  uint32_t header[4];
  if (size<32 || size>MaxBlob) return false;
  memcpy(header,data,sizeof header);
  const VkPhysicalDeviceProperties *p=&v->properties;
  return header[0]==32 && header[1]==VK_PIPELINE_CACHE_HEADER_VERSION_ONE &&
         header[2]==p->vendorID && header[3]==p->deviceID &&
         !memcmp((const char *)data+16,p->pipelineCacheUUID,16);
}

static void *load(const Vulkan *v,const PathChar *path,size_t *size) {
#ifdef _WIN32
  FILE *f=_wfopen(path,L"rb");
#else
  FILE *f=fopen(path,"rb");
#endif
  if (!f) return NULL;
  uint64_t header[2];
  void *p=NULL;
  if (fread(header,sizeof header,1,f)==1 && header[0]>=32 && header[0]<=MaxBlob) {
    size_t n=header[0];
    p=malloc(n);
    if (p && fread(p,1,n,f)==n && fgetc(f)==EOF && !ferror(f) &&
        bs_vk_hash(p,n)==header[1] && valid(v,p,n)) *size=n;
    else { free(p); p=NULL; }
  }
  fclose(f);
  return p;
}

const char *bs_vk_cache(Vulkan *v,uint64_t hash) {
  PathChar path[PathSize];
  size_t size=0;
  void *data=location(v,hash,path) ? load(v,path,&size) : NULL;
  VkPipelineCacheCreateInfo info={.sType=VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO,
                                  .initialDataSize=size,.pInitialData=data};
  VkPipelineCache cache=NULL;
  bool loaded=data && !v->fn.CreatePipelineCache(v->device,&info,NULL,&cache);
  free(data);
  if (!loaded) {
    info.initialDataSize=0;
    info.pInitialData=NULL;
    BS_VK(v->fn.CreatePipelineCache(v->device,&info,NULL,&cache));
  }
  v->cache=cache;
  if (getenv("BLOODSHOT_GPU_INFO"))
    fprintf(stderr,"trace: vulkan pipeline cache %s (%zu bytes)\n",loaded ? "loaded" : "cold",loaded ? size : 0);
  return NULL;
}

static void store(const PathChar *path,const void *data,size_t n) {
  PathChar temp[PathSize+64];
  uint64_t header[]={n,bs_vk_hash(data,n)};
#ifdef _WIN32
  char suffix[64];
  snprintf(suffix,sizeof suffix,".%lu.%lu.tmp",GetCurrentProcessId(),GetCurrentThreadId());
  size_t len=wcslen(path);
  memcpy(temp,path,len*sizeof *path);
  append(temp,len,suffix);
  HANDLE f=CreateFileW(temp,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
  if (f==INVALID_HANDLE_VALUE) return;
  DWORD wrote=0;
  bool ok=WriteFile(f,header,sizeof header,&wrote,NULL) && wrote==sizeof header &&
          WriteFile(f,data,(DWORD)n,&wrote,NULL) && wrote==n;
  if (!CloseHandle(f)) ok=false;
  if (ok && MoveFileExW(temp,path,MOVEFILE_REPLACE_EXISTING)) return;
  DeleteFileW(temp);
#else
  snprintf(temp,sizeof temp,"%s.XXXXXX",path);
  int fd=mkstemp(temp);
  if (fd<0) return;
  FILE *f=fdopen(fd,"wb");
  if (!f) { close(fd); remove(temp); return; }
  bool ok=fwrite(header,sizeof header,1,f)==1 && fwrite(data,1,n,f)==n;
  if (fclose(f)) ok=false;
  if (ok && !rename(temp,path)) return;
  remove(temp);
#endif
}

void bs_vk_save(Vulkan *v,uint64_t hash) {
  PathChar path[PathSize];
  size_t size=0;
  if (!location(v,hash,path) || v->fn.GetPipelineCacheData(v->device,v->cache,&size,NULL) ||
      size<32 || size>MaxBlob) return;
  void *p=malloc(size);
  if (!p) return;
  if (!v->fn.GetPipelineCacheData(v->device,v->cache,&size,p) && valid(v,p,size)) store(path,p,size);
  free(p);
}
