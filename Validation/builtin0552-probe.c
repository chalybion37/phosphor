#include "project/Source/BuiltinH264.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
struct Job{void(*run)(void*);void*data;};
static void*job(void*p){struct Job*j=p;j->run(j->data);return NULL;}
static void jobs(void*ctx,void(*run)(void*),void**data,int n){(void)ctx;pthread_t threads[4];struct Job args[4];for(int i=0;i<n;++i){args[i].run=run;args[i].data=data[i];pthread_create(&threads[i],NULL,job,&args[i]);}for(int i=0;i<n;++i)pthread_join(threads[i],NULL);}
int main(int argc,char**argv){int w=argc>1?atoi(argv[1]):7680,h=argc>2?atoi(argv[2]):4320;size_t n=(size_t)w*h;unsigned char*im=malloc(n*3/2);memset(im,80,n);memset(im+n,128,n/2);PhosphorH264*p=phosphor_h264_open(w,h,60,4,jobs,NULL);if(!p)return 2;FILE*f=fopen("builtin0552.264","wb");for(int i=0;i<3;++i){for(int y=h/4;y<h*3/4;++y)memset(im+y*w+w/4+i*4,220,w/2);const unsigned char*out;int size;if(phosphor_h264_encode(p,im,n*3/2,&out,&size))return 3;fwrite(out,1,size,f);printf("frame %d bytes %d\n",i,size);}fclose(f);phosphor_h264_close(p);free(im);return 0;}
