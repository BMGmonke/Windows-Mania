// Standalone ordinary-window fixture: separate process so production filters apply.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l){
 if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
 return DefWindowProcA(h,m,w,l);
}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE old,LPSTR cmd,int show){
 WNDCLASSA c={0};c.hInstance=inst;c.lpfnWndProc=proc;c.lpszClassName="SonicWindowsManiaTestWindow";
 c.hCursor=LoadCursor(NULL,IDC_ARROW);c.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassA(&c);
 HWND h=CreateWindowExA(WS_EX_APPWINDOW,c.lpszClassName,"Sonic Windows Mania window fixture",WS_OVERLAPPEDWINDOW,
  GetSystemMetrics(SM_XVIRTUALSCREEN)+200,GetSystemMetrics(SM_YVIRTUALSCREEN)+300,400,160,NULL,NULL,inst,NULL);
 if(!h)return 1;ShowWindow(h,SW_SHOWNOACTIVATE);MSG msg;
 while(GetMessageA(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessageA(&msg);}return 0;
}
