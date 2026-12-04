// Hardware APIs and HID message parsing stay off the simulation/menu thread.
// A stalled or reconnecting driver can only age out its own cached input.
typedef struct {DesktopGamepad pads[64];uint8 connected[64];unsigned vendor[64],product[64];ULONGLONG stamp[64];char names[16][MAXPNAMELEN];}DesktopControllerSnapshot;
static DesktopControllerSnapshot controllerPublished,controllerCached;
static SRWLOCK controllerPublishLock=SRWLOCK_INIT;
static volatile LONG controllerIOPhase,controllerHIDPhase,controllerIOThread,controllerHIDThread;
static void controllerHealth(const char*message){HANDLE f=CreateFileA("controller-health.log",FILE_APPEND_DATA,FILE_SHARE_READ|FILE_SHARE_WRITE,NULL,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);if(f!=INVALID_HANDLE_VALUE){char line[240];int length=snprintf(line,sizeof(line),"tick=%llu %s\n",(unsigned long long)GetTickCount64(),message);DWORD written;WriteFile(f,line,(DWORD)length,&written,NULL);CloseHandle(f);}}
static void controllerPublish(int index,DesktopGamepad*pad,int connected,unsigned vendor,unsigned product,const char*name){
 AcquireSRWLockExclusive(&controllerPublishLock);controllerPublished.pads[index]=*pad;controllerPublished.connected[index]=connected;controllerPublished.vendor[index]=vendor;controllerPublished.product[index]=product;controllerPublished.stamp[index]=GetTickCount64();if(name&&index>=32&&index<48)snprintf(controllerPublished.names[index-32],MAXPNAMELEN,"%s",name);ReleaseSRWLockExclusive(&controllerPublishLock);
}
static LRESULT CALLBACK controllerInputProc(HWND h,UINT message,WPARAM w,LPARAM l){
 if(message==WM_INPUT){InterlockedExchange(&controllerHIDPhase,2);rawBuddyInput((HRAWINPUT)l);InterlockedExchange(&controllerHIDPhase,1);}
 if(message==WM_INPUT_DEVICE_CHANGE&&w==GIDC_REMOVAL){for(int n=0;n<8;n++)if(rawPads[n].device==(HANDLE)l){memset(&rawPads[n],0,sizeof(rawPads[n]));controllerHealth("HID disconnected");}return 0;}
 return DefWindowProcA(h,message,w,l);
}
static DWORD WINAPI controllerHIDWorker(void*unused){
 InterlockedExchange(&controllerHIDThread,GetCurrentThreadId());WNDCLASSA cls={0};cls.hInstance=GetModuleHandle(NULL);cls.lpszClassName="DesktopManiaControllerInput";cls.lpfnWndProc=controllerInputProc;RegisterClassA(&cls);
 HWND window=CreateWindowExA(0,cls.lpszClassName,"",0,0,0,0,0,HWND_MESSAGE,NULL,cls.hInstance,NULL);if(!window){controllerHealth("HID input window failed");return 0;}
 RAWINPUTDEVICE devices[]={{1,4,RIDEV_INPUTSINK|RIDEV_DEVNOTIFY,window},{1,5,RIDEV_INPUTSINK|RIDEV_DEVNOTIFY,window},{1,8,RIDEV_INPUTSINK|RIDEV_DEVNOTIFY,window}};
 if(!RegisterRawInputDevices(devices,3,sizeof(RAWINPUTDEVICE))){controllerHealth("HID registration failed");DestroyWindow(window);return 0;}
 controllerHealth("HID worker ready");for(;;){InterlockedExchange(&controllerHIDPhase,1);MSG msg;for(int i=0;i<128&&PeekMessageA(&msg,NULL,0,0,PM_REMOVE);i++){if(msg.message==WM_QUIT)return 0;TranslateMessage(&msg);DispatchMessageA(&msg);}InterlockedExchange(&controllerHIDPhase,3);discoverSwitchPads();
  for(int n=0;n<8;n++){DesktopRawPad*p=&rawPads[n];int alive=p->device&&p->metadata&&!p->isXinput&&GetTickCount64()-p->reportAt<1000;controllerPublish(16+n,&p->pad,alive,p->vendor,p->product,NULL);}Sleep(4);
 }
}
static DWORD WINAPI controllerDeviceWorker(void*unused){
 InterlockedExchange(&controllerIOThread,GetCurrentThreadId());const char*names[]={"xinput1_4.dll","xinput1_3.dll","xinput9_1_0.dll"};for(int i=0;i<3&&!desktopGetPad;i++){HMODULE dll=LoadLibraryA(names[i]);if(dll)desktopGetPad=(void*)GetProcAddress(dll,"XInputGetState");}
 ULONGLONG padRetry[4]={0},joyRetry[16]={0};int padAlive[4]={0},joyAlive[16]={0};JOYCAPSA caps[16]={0};ULONGLONG devicesAt=0;UINT devices=0;
 controllerHealth("device polling worker ready");if(getenv("DESKTOP_MANIA_CONTROLLER_STALL_TEST")){controllerHealth("test driver stall begin");InterlockedExchange(&controllerIOPhase,99);Sleep(3000);controllerHealth("test driver stall end");InterlockedExchange(&controllerIOPhase,1);}
 for(;;){ULONGLONG now=GetTickCount64();int budget=1;
  for(int n=0;n<4;n++)if(desktopGetPad&&now>=padRetry[n]){if(!padAlive[n]&&budget--<=0)continue;DesktopPadState state={0};InterlockedExchange(&controllerIOPhase,10+n);int alive=desktopGetPad(n,&state)==0;padAlive[n]=alive;padRetry[n]=alive?now+8:now+2000;controllerPublish(n,&state.pad,alive,0x45E,0,NULL);}
  if(now>=devicesAt){InterlockedExchange(&controllerIOPhase,20);devices=MIN(16,joyGetNumDevs());devicesAt=now+1000;}
  for(UINT n=0;n<devices;n++)if(now>=joyRetry[n]){if(!joyAlive[n]&&budget--<=0)continue;JOYINFOEX joy={sizeof(joy),JOY_RETURNALL};InterlockedExchange(&controllerIOPhase,32+n);int alive=joyGetPosEx(n,&joy)==JOYERR_NOERROR;
   if(alive&&!joyAlive[n])alive=joyGetDevCapsA(n,&caps[n],sizeof(caps[n]))==JOYERR_NOERROR;joyAlive[n]=alive;joyRetry[n]=alive?now+8:now+2000;DesktopGamepad pad={0};JOYCAPSA*c=&caps[n];
   if(alive){if(c->wXmax>c->wXmin)pad.lx=CLAMP(((long long)joy.dwXpos-c->wXmin)*65534/(c->wXmax-c->wXmin)-32767,-32767,32767);if(c->wYmax>c->wYmin)pad.ly=CLAMP(32767-((long long)joy.dwYpos-c->wYmin)*65534/(c->wYmax-c->wYmin),-32767,32767);if(joy.dwButtons)pad.buttons|=0x100;for(int face=0;face<4;face++)if(joy.dwButtons&(1<<face))pad.buttons|=0x1000<<face;if(joy.dwPOV!=JOY_POVCENTERED){DWORD hat=joy.dwPOV;if(hat>=31500||hat<=4500)pad.buttons|=1;if(hat>=4500&&hat<=13500)pad.buttons|=8;if(hat>=13500&&hat<=22500)pad.buttons|=2;if(hat>=22500&&hat<=31500)pad.buttons|=4;}}
   controllerPublish(32+n,&pad,alive,c->wMid,c->wPid,c->szPname);
  }InterlockedExchange(&controllerIOPhase,1);Sleep(4);
 }
}
static void controllerSnapshot(void){
 static int started;if(!started){started=1;HANDLE hid=CreateThread(NULL,0,controllerHIDWorker,NULL,0,NULL),poll=CreateThread(NULL,0,controllerDeviceWorker,NULL,0,NULL);if(hid)CloseHandle(hid);else controllerHealth("HID worker could not start");if(poll)CloseHandle(poll);else controllerHealth("poll worker could not start");}
 if(TryAcquireSRWLockShared(&controllerPublishLock)){memcpy(&controllerCached,&controllerPublished,sizeof(controllerCached));ReleaseSRWLockShared(&controllerPublishLock);}
 ULONGLONG now=GetTickCount64();for(int i=0;i<64;i++)if(controllerCached.connected[i]&&now-controllerCached.stamp[i]<500){controllerPads[i]=controllerCached.pads[i];controllerConnected[i]=1;}
 for(int n=0;n<16;n++)if(controllerConnected[32+n]){int index=32+n,duplicate=0;for(int x=0;x<4;x++)if(controllerConnected[x]&&(controllerCached.vendor[index]==0x45E||strstr(controllerCached.names[n],"Xbox")||strstr(controllerCached.names[n],"XBOX")))duplicate=1;
  for(int r=16;r<24;r++)if(controllerConnected[r]&&((controllerCached.vendor[index]==controllerCached.vendor[r]&&controllerCached.product[index]==controllerCached.product[r])||(controllerCached.vendor[r]==0x54C&&strstr(controllerCached.names[n],"Wireless Controller"))||(controllerCached.vendor[r]==0x57E&&strstr(controllerCached.names[n],"Pro Controller"))))duplicate=1;
  if(duplicate)controllerConnected[index]=0;
 }
}
