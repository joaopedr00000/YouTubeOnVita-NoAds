/* First-run identity notice and optional fork preferences import. No old file is modified or removed. */
#ifndef FORK_MIGRATION_SCREEN_H
#define FORK_MIGRATION_SCREEN_H
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/io/stat.h>
#include <psp2/io/fcntl.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#define MIG_PITCH 1024
#define MIG_BYTES ((MIG_PITCH*544u*4u+0x3ffffu)&~0x3ffffu)
static const char mig_chars[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-:/. _";
static const uint8_t mig_font[][7]={
{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,14},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14},
{0,0,0,31,0,0,0},{0,4,4,0,4,4,0},{1,2,2,4,8,8,16},{0,0,0,0,0,4,4},{0,0,0,0,0,0,0},{0,0,0,0,0,0,31}};
static void mig_rect(uint32_t *p,int x,int y,int w,int h,uint32_t color){
 for(int j=y;j<y+h&&j<544;j++)for(int i=x;i<x+w&&i<960;i++)if(i>=0&&j>=0)p[j*MIG_PITCH+i]=color;
}
static void mig_text(uint32_t *p,int x,int y,int scale,const char *s,uint32_t color){
 for(;*s&&x<950;s++,x+=6*scale){
  char c=*s;if(c>='a'&&c<='z')c=(char)(c-'a'+'A');
  const char *g=strchr(mig_chars,c);if(!g)continue;
  for(int row=0;row<7;row++)for(int col=0;col<5;col++)
   if(mig_font[g-mig_chars][row]&(1<<(4-col)))mig_rect(p,x+col*scale,y+row*scale,scale,scale,color);
 }
}
static int mig_exists(const char *path){SceIoStat st;return path&&sceIoGetstat(path,&st)>=0;}
/* Use a visible, non-empty marker and recognize already initialized data.
 * Legacy files are only inspected; only the old fork's addons.cfg can be imported. */
static int mig_path(char *out,size_t size,const char *dir,const char *leaf){
 if(!dir||!*dir)return 0;
 int n=snprintf(out,size,"%s/%s",dir,leaf);
 return n>0&&(size_t)n<size;
}
static int mig_file_exists(const char *dir,const char *leaf){
 char p[256];return mig_path(p,sizeof(p),dir,leaf)&&mig_exists(p);
}
static int mig_initialized(const char *dir){
 return mig_file_exists(dir,"migration-complete-v2.txt")||
        mig_file_exists(dir,".identity-notice-v1")||
        mig_file_exists(dir,"storage")||
        mig_file_exists(dir,"addons.cfg");
}
static int mig_save_marker(const char *dir){
 char p[256];static const char data[]="migration-notice-confirmed-v2\n";
 if(!mig_path(p,sizeof(p),dir,"migration-complete-v2.txt"))return 0;
 sceIoMkdir(dir,0777);
 if(mig_exists(p))return 1;
 SceUID f=sceIoOpen(p,SCE_O_WRONLY|SCE_O_CREAT|SCE_O_EXCL,0666);
 if(f<0)return mig_exists(p);
 int written=sceIoWrite(f,data,sizeof(data)-1);
 int closed=sceIoClose(f);
 if(written!=(int)(sizeof(data)-1)||closed<0){sceIoRemove(p);return 0;}
 return mig_exists(p);
}
static int mig_import_addons(const char *new_dir,const char *old_data){
 char src[256],dst[256],buf[384];
 if(!mig_path(src,sizeof(src),old_data,"addons.cfg")||
    !mig_path(dst,sizeof(dst),new_dir,"addons.cfg"))return 0;
 if(mig_exists(dst)||!mig_exists(src))return 1;
 SceUID in=sceIoOpen(src,SCE_O_RDONLY,0);if(in<0)return 0;
 int n=sceIoRead(in,buf,sizeof(buf));int closed=sceIoClose(in);
 if(n<=0||n>=(int)sizeof(buf)||closed<0)return 0;
 sceIoMkdir(new_dir,0777);
 SceUID out=sceIoOpen(dst,SCE_O_WRONLY|SCE_O_CREAT|SCE_O_EXCL,0666);
 if(out<0)return mig_exists(dst);
 int written=sceIoWrite(out,buf,n);closed=sceIoClose(out);
 if(written!=n||closed<0){sceIoRemove(dst);return 0;}
 return 1;
}
/* Return 0 to exit before normal initialization, 1 to continue. No automatic backup
 * claim: the user explicitly confirms their PC backup or chooses a fresh start. */
static int fork_migration_screen(const char *new_dir,const char *old_id,const char *new_id,const char *old_data,const char *extra_data){
 char old_app[96],ids[100];
 if(mig_initialized(new_dir)){mig_save_marker(new_dir);return 1;}
 snprintf(old_app,sizeof(old_app),"ux0:app/%s",old_id);
 if(!mig_exists(old_app)&&!mig_exists(old_data)&&!mig_exists(extra_data))return 1;
 SceDisplayFrameBuf saved,frame;memset(&saved,0,sizeof(saved));saved.size=sizeof(saved);
 if(sceDisplayGetFrameBuf(&saved,SCE_DISPLAY_SETBUF_NEXTFRAME)<0)saved.base=NULL;
 SceUID block=sceKernelAllocMemBlock("ForkMigration",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,MIG_BYTES,NULL);
 if(block<0)return 0;
 uint32_t *pixels=NULL;
 if(sceKernelGetMemBlockBase(block,(void**)&pixels)<0){sceKernelFreeMemBlock(block);return 0;}
 memset(pixels,0,MIG_BYTES);mig_rect(pixels,0,0,960,544,0xff241a18);
 mig_rect(pixels,0,0,960,100,0xff6543a0);mig_text(pixels,42,36,4,"MIGRATION / MIGRACAO",0xffffffff);
 snprintf(ids,sizeof(ids),"%s  /  %s",old_id,new_id);
 mig_text(pixels,42,125,3,ids,0xffe5d3ff);
 mig_text(pixels,42,175,2,"OLD APP AND DATA WILL NOT BE DELETED.",0xffffffff);
 mig_text(pixels,42,205,2,"APP ANTIGO E DADOS SERAO PRESERVADOS.",0xffffffff);
 mig_text(pixels,42,255,2,"BACK UP VIA VITASHELL USB AND PC TOOL.",0xffe5d3ff);
 mig_text(pixels,42,285,2,"LOGIN SEPARADO. X IMPORTA PREFERENCIAS.",0xffe5d3ff);
 mig_rect(pixels,42,335,876,45,0xff375f31);mig_text(pixels,58,350,2,"X - BACKUP FEITO / IMPORTAR CONFIG",0xffffffff);
 mig_rect(pixels,42,390,876,45,0xff573e38);mig_text(pixels,58,405,2,"O - EXIT / SAIR PARA BACKUP",0xffffffff);
 mig_rect(pixels,42,445,876,45,0xff57504a);mig_text(pixels,58,460,2,"TRIANGLE - CONTINUE WITHOUT BACKUP",0xffffffff);
 memset(&frame,0,sizeof(frame));frame.size=sizeof(frame);frame.base=pixels;frame.pitch=MIG_PITCH;
 frame.pixelformat=SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;frame.width=960;frame.height=544;
 if(sceDisplaySetFrameBuf(&frame,SCE_DISPLAY_SETBUF_NEXTFRAME)<0){sceKernelFreeMemBlock(block);return 0;}
 int decision=0,previous=-1;
 while(sceDisplayWaitVblankStart()>=0){
  SceCtrlData pad;memset(&pad,0,sizeof(pad));if(sceCtrlPeekBufferPositive(0,&pad,1)<=0)continue;
  int now=(int)(pad.buttons&(SCE_CTRL_CROSS|SCE_CTRL_CIRCLE|SCE_CTRL_TRIANGLE));
  if(previous>=0&&now!=0&&previous==0){
   if(now==SCE_CTRL_CIRCLE){decision=0;break;}
   if(now==SCE_CTRL_CROSS){decision=2;break;}
   if(now==SCE_CTRL_TRIANGLE){decision=1;break;}
  }previous=now;
 }
 /* Never free a buffer while it is still scanned out. */
 if(sceDisplaySetFrameBuf(saved.base?&saved:NULL,SCE_DISPLAY_SETBUF_NEXTFRAME)>=0&&sceDisplayWaitSetFrameBuf()>=0)sceKernelFreeMemBlock(block);
 else return 0;
 if(decision==2&&!mig_import_addons(new_dir,old_data))return 0;
 if(decision&&!mig_save_marker(new_dir)&&!mig_initialized(new_dir))return 0;
 return decision!=0;
}
#endif
