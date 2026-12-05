#include "BuiltinH264.h"
#include <stdlib.h>
#include <string.h>
#define H264E_SVC_API 0
#define H264E_MAX_THREADS 4
#define H264E_ENABLE_DENOISE 0
#define MINIH264_IMPLEMENTATION
#include "../vendor/minih264/minih264e.h"
struct PhosphorH264{int width,height;void*persist,*scratch;unsigned char*planar;};
void phosphor_h264_close(PhosphorH264*p){if(p){free(p->planar);free(p->scratch);free(p->persist);free(p);}}
PhosphorH264* phosphor_h264_open(int w,int h,int fps,int threads,PhosphorH264Jobs jobs,void*token){
 if(w<2||h<2||(w|h)&1||w>8192||h>8192||fps<15||fps>60||((w+15)/16)*((h+15)/16)>139264)return NULL;
 PhosphorH264*p=(PhosphorH264*)calloc(1,sizeof(*p));if(!p)return NULL;p->width=w;p->height=h;
 H264E_create_param_t param={0};param.width=w;param.height=h;param.gop=fps*2;param.const_input_flag=1;param.max_threads=jobs?(threads<1?1:threads>4?4:threads):1;param.run_func_in_thread=jobs;param.token=token;param.enableNEON=1;
 int mbs=((w+15)/16)*((h+15)/16);long long mbps=(long long)mbs*fps;param.phosphor_level_idc=mbs>36864?(mbps>4177920?61:60):mbps>983040?52:(mbps>522240||mbs>8704)?51:(mbps>245760||mbs>8192)?42:(mbps>216000||mbs>5120)?40:(mbps>108000||mbs>3600)?32:(mbps>40500||mbs>1620)?31:30;param.phosphor_fps=fps;
 int a=0,b=0;if(H264E_sizeof(&param,&a,&b)||a<=0||b<=0||a>1024*1024*1024||b>1024*1024*1024){phosphor_h264_close(p);return NULL;}
 p->persist=malloc((size_t)a);p->scratch=malloc((size_t)b);p->planar=(unsigned char*)malloc((size_t)w*h*3/2);
 if(!p->persist||!p->scratch||!p->planar||H264E_init((H264E_persist_t*)p->persist,&param)){phosphor_h264_close(p);return NULL;}return p;
}
int phosphor_h264_encode(PhosphorH264*p,const unsigned char*nv12,size_t bytes,const unsigned char**data,int*size){
 if(!p||!nv12||!data||!size||bytes!=(size_t)p->width*p->height*3/2)return -1;size_t pixels=(size_t)p->width*p->height;memcpy(p->planar,nv12,pixels);for(size_t i=0;i<pixels/4;++i){p->planar[pixels+i]=nv12[pixels+i*2];p->planar[pixels+pixels/4+i]=nv12[pixels+i*2+1];}
 H264E_io_yuv_t image={{p->planar,p->planar+pixels,p->planar+pixels+pixels/4},{p->width,p->width/2,p->width/2}};
 H264E_run_param_t run={0};run.encode_speed=H264E_SPEED_BALANCED;run.qp_min=18;run.qp_max=18;run.desired_frame_bytes=(int)(pixels/16);
 unsigned char*out=NULL;int result=H264E_encode((H264E_persist_t*)p->persist,(H264E_scratch_t*)p->scratch,&run,&image,&out,size);*data=out;return result;
}
