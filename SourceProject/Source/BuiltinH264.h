#pragma once
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct PhosphorH264 PhosphorH264;
typedef void (*PhosphorH264Jobs)(void*,void (*)(void*),void**,int);
PhosphorH264* phosphor_h264_open(int width,int height,int fps,int threads,PhosphorH264Jobs jobs,void*token);
int phosphor_h264_encode(PhosphorH264*,const unsigned char*nv12,size_t bytes,const unsigned char**data,int*size);
void phosphor_h264_close(PhosphorH264*);
#ifdef __cplusplus
}
#endif
