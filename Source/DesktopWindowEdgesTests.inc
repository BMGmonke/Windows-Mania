// Exercise the movement path at both edges, rather than just stationary carrying.
static int windowEdgesFixture(void){
 removeBosses();removeOpponent();setBuddy(0);resetPlayer();party79Fixture();
 int savedCollision=windowCollision,savedWrap=wrapScreen;
 windowCollision=1;wrapScreen=0;int cases=0,walkedOff=0,momentum=0;
 for(int id=0;id<DESKTOP_PARTY_COUNT;id++)for(int selection=0;selection<2;selection++)for(int direction=-1;direction<=1;direction+=2){
  EntityPlayer*p=RSDK_GET_ENTITY(id,Player);Hitbox*h=Player_GetHitbox(p);
  Surface*w=surfaces;surfaceCount=1;memset(w,0,sizeof(*w));
  w->h=selection?DESKTOP_SELECTION_HANDLE:(HWND)(INT_PTR)0x12345;
  w->l=worldW/2-70;w->rgt=worldW/2+70;w->t=worldH/2;w->b=w->t+60;
  w->r=(RECT){originX+(int)(w->l*scaleX),originY+(int)(w->t*scaleY),originX+(int)(w->rgt*scaleX),originY+(int)(w->b*scaleY)};
  // Preserve exact world coordinates used by carry, including display scaling.
  w->l=wx(w->r.left);w->rgt=wx(w->r.right);w->t=wy(w->r.top);w->b=wy(w->r.bottom);
  p->position=(Vector2){fixed((w->l+w->rgt)/2),fixed(w->t-h->bottom)};
  p->state=Player_State_Ground;p->interaction=true;p->onGround=true;p->deathType=0;
  p->collisionMode=p->angle=0;p->collisionFlagV=0;p->velocity=(Vector2){fixed(direction*6),0};p->groundVel=fixed(direction*6);
  if(!id){standingWindow=w->h;standingRect=w->r;supportY=w->t;supportLeft=w->l;supportRight=w->rgt;}
  else{supportWindows[id]=w->h;supportRects[id]=w->r;supportYs[id]=w->t;supportLs[id]=w->l;supportRs[id]=w->rgt;}
  int falling=0;for(int t=0;t<32;t++){
   desktopCarryBefore(p);Desktop_Move(p,h,h);
   if(!p->onGround){falling=1;p->velocity.y+=0x3800;}
  }
  int beyond=direction>0?p->position.x+fixed(h->left)>=fixed(w->rgt):p->position.x+fixed(h->right)<=fixed(w->l);
  walkedOff+=falling&&beyond&&p->position.y>fixed(w->t-h->bottom);
  momentum+=p->velocity.x==fixed(direction*6);cases++;
 }
 char line[180];snprintf(line,sizeof(line),"WINDOWEDGES cases=%d actors=5 surfaces=windowAndSelection walkedOff=%d momentumPreserved=%d",cases,walkedOff,momentum);logLine(line);
 surfaceCount=0;standingWindow=NULL;supportY=-1;memset(supportWindows,0,sizeof(supportWindows));
 windowCollision=savedCollision;wrapScreen=savedWrap;removeOpponent();setBuddy(0);resetPlayer();return 1;
}
static int realWindowEdgesFixture(void){
 removeBosses();removeOpponent();setBuddy(0);resetPlayer();
 int savedCollision=windowCollision,savedReal=testRealWindows,savedWrap=wrapScreen;
 Entity*savedEntity=SceneInfo->entity;uint16 savedSlot=SceneInfo->entitySlot;
 windowCollision=1;testRealWindows=1;wrapScreen=0;int cases=0,walkedOff=0;
 POINT at={mainMonitor.left+200,mainMonitor.top+300};
 for(int dummy=0;dummy<2;dummy++){
  HWND h=dummy?spawnDummyTab(at):CreateWindowExA(WS_EX_TOOLWINDOW,"STATIC","Sonic Windows Mania window fixture",WS_OVERLAPPEDWINDOW,at.x,at.y,400,160,NULL,NULL,GetModuleHandle(NULL),NULL);
  if(!h)continue;
  SetWindowTextA(h,"Sonic Windows Mania window fixture");SetWindowPos(h,HWND_TOPMOST,at.x,at.y,400,160,SWP_NOACTIVATE|SWP_SHOWWINDOW);
  for(int direction=-1;direction<=1;direction+=2){
   EntityPlayer*p=player();p->stateInput=StateMachine_None;p->state=Player_State_Ground;
   p->left=p->right=p->up=p->down=p->jumpPress=p->jumpHold=false;
   p->onGround=p->interaction=true;p->deathType=0;p->collisionMode=p->angle=0;p->collisionFlagV=0;
   p->groundVel=fixed(direction*6);p->velocity=(Vector2){p->groundVel,0};p->invincibleTimer=9999;
   RECT r;GetWindowRect(h,&r);Hitbox*box=Player_GetHitbox(p);
   standingWindow=h;standingRect=r;supportY=wy(r.top);supportLeft=wx(r.left);supportRight=wx(r.right);
   p->position=(Vector2){fixed(wx((r.left+r.right)/2)),fixed(wy(r.top)-box->bottom)};
   int falling=0;for(int t=0;t<48;t++){
    surfaceCount=0;EnumWindows(enumWindows,0);SceneInfo->entity=(Entity*)p;SceneInfo->entitySlot=0;Player_Update();falling|=!p->onGround;
   }
   box=Player_GetHitbox(p);int beyond=direction>0?(p->position.x>>16)+box->left>=wx(r.right):(p->position.x>>16)+box->right<=wx(r.left);
   walkedOff+=falling&&beyond&&p->position.y>fixed(wy(r.top)-box->bottom);cases++;
  }
  if(dummy)PostMessageA(h,WM_CLOSE,0,0);else DestroyWindow(h);
 }
 SceneInfo->entity=savedEntity;SceneInfo->entitySlot=savedSlot;
 windowCollision=savedCollision;testRealWindows=savedReal;wrapScreen=savedWrap;standingWindow=NULL;supportY=-1;surfaceCount=0;
 char line[160];snprintf(line,sizeof(line),"REALWINDOWEDGES cases=%d ordinaryAndDummy=1 nativePlayerUpdates=192 walkedOff=%d",cases,walkedOff);logLine(line);resetPlayer();return 1;
}
