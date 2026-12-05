#pragma once
#include "LiveSurfaces.h"
#if JUCE_WINDOWS
#include <windows.h>
#include "WinGpuWindow.h"
// Separate owned child HWNDs: the DAW's window pixel format is never changed.
class NativeStageView final:public juce::HWNDComponent {
 livepresentation::Surfaces&surfaces;int role;HWND window=nullptr;HMODULE module=nullptr;std::wstring klass;
 static LRESULT CALLBACK procedure(HWND hwnd,UINT message,WPARAM w,LPARAM l){if(message==WM_NCHITTEST)return HTTRANSPARENT;if(message==WM_ERASEBKGND)return 1;if(message==WM_PAINT){ValidateRect(hwnd,nullptr);return 0;}return DefWindowProcW(hwnd,message,w,l);}
public:
 NativeStageView(livepresentation::Surfaces&s,int index):surfaces(s),role(index){setInterceptsMouseClicks(false,false);GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&procedure),&module);klass=L"PhosphorGpuDisplay_"+std::to_wstring(reinterpret_cast<uintptr_t>(&procedure));WNDCLASSW wc{};wc.style=CS_OWNDC;wc.lpfnWndProc=procedure;wc.hInstance=module;wc.lpszClassName=klass.c_str();if(!RegisterClassW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return;window=CreateWindowExW(0,klass.c_str(),L"",WS_POPUP|WS_CLIPSIBLINGS|WS_CLIPCHILDREN,0,0,1,1,nullptr,nullptr,module,nullptr);if(!window)return;HDC dc=GetDC(window);bool ok=dc&&wingpuwindow::prepare(dc);if(dc)ReleaseDC(window,dc);if(!ok){DestroyWindow(window);window=nullptr;return;}setHWND(window);surfaces.attach(role,reinterpret_cast<uintptr_t>(window));}
 ~NativeStageView()override{if(window)surfaces.detach(role,reinterpret_cast<uintptr_t>(window),[this]{setHWND(nullptr);window=nullptr;});if(module)UnregisterClassW(klass.c_str(),module);}
 void update(bool showing,juce::Rectangle<int>area){setBounds(area);if(!window)return;surfaces.enable(role,reinterpret_cast<uintptr_t>(window),showing&&area.getWidth()>1&&area.getHeight()>1);setVisible(showing&&surfaces.ready(role,reinterpret_cast<uintptr_t>(window)));}
 bool active(){return window&&isVisible()&&surfaces.ready(role,reinterpret_cast<uintptr_t>(window));}
};
#endif
