#pragma once
#ifdef _WIN32
#include <windows.h>
namespace wingpuwindow {
// Called on the thread owning a newly created window, before publishing its DC.
inline bool prepare(HDC dc){if(GetPixelFormat(dc))return true;PIXELFORMATDESCRIPTOR pf{};pf.nSize=sizeof(pf);pf.nVersion=1;pf.dwFlags=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;pf.iPixelType=PFD_TYPE_RGBA;pf.cColorBits=32;pf.cAlphaBits=8;pf.iLayerType=PFD_MAIN_PLANE;int format=ChoosePixelFormat(dc,&pf);PIXELFORMATDESCRIPTOR actual{};if(format&&DescribePixelFormat(dc,format,sizeof(actual),&actual)&&(actual.dwFlags&PFD_GENERIC_FORMAT)){int count=DescribePixelFormat(dc,1,sizeof(actual),&actual);for(int i=1;i<=count;++i){DescribePixelFormat(dc,i,sizeof(actual),&actual);DWORD required=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;if((actual.dwFlags&required)==required&&!(actual.dwFlags&PFD_GENERIC_FORMAT)&&actual.iPixelType==PFD_TYPE_RGBA&&actual.cColorBits>=24&&actual.cAlphaBits>=8){format=i;break;}}}if(!format)return false;DescribePixelFormat(dc,format,sizeof(pf),&pf);return SetPixelFormat(dc,format,&pf)!=0;}
}
#endif
