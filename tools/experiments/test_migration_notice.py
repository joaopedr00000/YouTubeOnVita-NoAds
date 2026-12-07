#!/usr/bin/env python3
"""Compile actual migration persistence helpers with a tiny fake Vita filesystem."""
from pathlib import Path
import subprocess
import tempfile

header = Path("migration_screen.h").read_text()
start = header.index("static int mig_exists(")
end = header.index("/* Return 0 to exit", start)
helpers = header[start:end]
harness = r'''
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
typedef int SceUID;
typedef struct {int dummy;} SceIoStat;
enum {SCE_O_RDONLY=1,SCE_O_WRONLY=2,SCE_O_CREAT=4,SCE_O_EXCL=8};
typedef struct { char path[256], data[512]; int len,used; } Entry;
static Entry fs[16];
static int short_write;
static int find(const char *p){for(int i=0;i<16;i++)if(fs[i].used&&!strcmp(fs[i].path,p))return i;return -1;}
static int add(const char *p,const char *data){for(int i=0;i<16;i++)if(!fs[i].used){fs[i].used=1;strcpy(fs[i].path,p);fs[i].len=strlen(data);strcpy(fs[i].data,data);return i;}return -1;}
static int sceIoGetstat(const char*p,SceIoStat*s){(void)s;return find(p)<0?-1:0;}
static int sceIoMkdir(const char*p,int mode){(void)p;(void)mode;return 0;}
static int sceIoOpen(const char*p,int flags,int mode){(void)mode;int i=find(p);if(i>=0)return flags&SCE_O_EXCL?-1:i;if(flags&SCE_O_CREAT)return add(p,"");return -1;}
static int sceIoRead(int i,void*p,size_t n){size_t len=fs[i].len;if(len>n)len=n;memcpy(p,fs[i].data,len);return len;}
static int sceIoWrite(int i,const void*p,size_t n){if(short_write&&n)n--;memcpy(fs[i].data,p,n);fs[i].data[n]=0;fs[i].len=n;return n;}
static int sceIoClose(int i){(void)i;return 0;}
static int sceIoRemove(const char*p){int i=find(p);if(i<0)return -1;fs[i].used=0;return 0;}
'''
cases = r'''
int main(void){
 const char *dir="ux0:data/youtubevita-noads-v2",*old="ux0:data/youtubevita-noads";
 assert(!mig_initialized(dir));
 assert(mig_save_marker(dir)); assert(mig_initialized(dir)); assert(mig_save_marker(dir));
 assert(fs[find("ux0:data/youtubevita-noads-v2/migration-complete-v2.txt")].len>0);
 memset(fs,0,sizeof(fs)); add("ux0:data/youtubevita-noads-v2/storage","");
 assert(mig_initialized(dir));
 memset(fs,0,sizeof(fs)); add("ux0:data/youtubevita-noads-v2/.identity-notice-v1","");
 assert(mig_initialized(dir));
 memset(fs,0,sizeof(fs)); add("ux0:data/youtubevita-noads/addons.cfg","adblock=1\n");
 assert(mig_import_addons(dir,old)); assert(mig_initialized(dir));
 assert(!strcmp(fs[find("ux0:data/youtubevita-noads-v2/addons.cfg")].data,"adblock=1\n"));
 strcpy(fs[find("ux0:data/youtubevita-noads-v2/addons.cfg")].data,"local");
 assert(mig_import_addons(dir,old)); assert(!strcmp(fs[find("ux0:data/youtubevita-noads-v2/addons.cfg")].data,"local"));
 assert(!strcmp(fs[find("ux0:data/youtubevita-noads/addons.cfg")].data,"adblock=1\n"));
 memset(fs,0,sizeof(fs)); add("ux0:data/youtubevita/addons.cfg","original");
 assert(mig_import_addons(dir,old)); assert(!mig_initialized(dir));
 short_write=1; assert(!mig_save_marker(dir)); assert(!mig_initialized(dir));
 add("ux0:data/youtubevita-noads/addons.cfg","adblock=1\n");
 assert(!mig_import_addons(dir,old)); assert(!mig_initialized(dir));
 puts("PASS: migration persistence, prior initialization, legacy marker, safe import, no overwrite, original isolation, write failures");
 return 0;
}
'''
assert "if(mig_initialized(new_dir)){mig_save_marker(new_dir);return 1;}" in header
assert "decision==2&&!mig_import_addons(new_dir,old_data)" in header
with tempfile.TemporaryDirectory() as d:
    src = Path(d)/"test.c"
    exe = Path(d)/"test"
    src.write_text(harness+helpers+cases)
    subprocess.run(["cc","-std=c99","-Wall","-Wextra","-Werror",str(src),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
