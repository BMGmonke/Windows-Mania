// Test-only native update/drag regression checks. Never runs during normal play.
typedef struct{uint16 classID;void(*update)(void);size_t size;const char*name;}DragAudit;
static void woodrowBombFixture(void){clearItems();spawnStressSilent=1;EntityWoodrow*b=CREATE_ENTITY(Woodrow,INT_TO_VOID(true),fixed(300),fixed(160));b->active=ACTIVE_NORMAL;dragItemSlot=RSDK.GetEntitySlot(b);dragItemClass=b->classID;}
static void woodrowReadyFixture(void){clearItems();spawnStressSilent=1;EntityWoodrow*b=CREATE_ENTITY(Woodrow,NULL,fixed(300),fixed(160));b->active=ACTIVE_NORMAL;dragItemSlot=RSDK.GetEntitySlot(b);dragItemClass=b->classID;}
static void debugPreviewFixture(const char*name,int variant,int x,int y){
 clearItems();removeBosses();editorClearAll();resetPlayer();removeOpponent();setBuddy(0);stopRandomSpawns(-1);spawnStressSilent=1;editorMode=0;
 if(!DebugMode->debugActive)toggleDebug();int cls=RSDK.FindObject(name);
 for(int n=0;n<DebugMode->itemCount;n++)if(DebugMode->classIDs[n]==cls){DebugMode->itemID=n;DebugMode->itemType=variant;break;}
 if(cls==ItemBox->classID&&y<520){editorChangeAct(0);editorPlace(6,0,x,y+16);int floor,angle;if(editorFloor(x,y-32,y+48,0,&floor,&angle))y=floor-16;}
 player()->position=(Vector2){fixed(x),fixed(y)};debugPreviewCapture=1;woodrowRecordIndex=0;woodrowRecordRemaining=1;
}
static void woodrowRecordFixture(int variant){clearItems();editorClearAll();resetPlayer();removeOpponent();setBuddy(0);spawnStressSilent=1;int index=-1;for(int n=0;n<DebugMode->itemCount;n++)if(DebugMode->classIDs[n]==Woodrow->classID)index=n;spawnVariant(index,variant%2,300,460);EntityPlayer*p=player();p->position=(Vector2){fixed(worldW-40),fixed(worldH-20)};p->blinkTimer=0;p->rings=10;woodrowRecordVariant=variant%2;woodrowRecordIndex=0;woodrowRecordRemaining=600;}
static void woodrowBombReport(void){for(int n=TEMPENTITY_START;n<ENTITY_COUNT;n++){EntityWoodrow*b=RSDK_GET_ENTITY(n,Woodrow);if(b->classID!=Woodrow->classID)continue;const SpriteFrame*f=nativeSpriteFrame(&b->animator);char line[240];snprintf(line,sizeof(line),"WOODROW BOMB slot=%d drawn=%d visible=%d group=%d animation=%d frame=%d/%d sprite=%dx%d sheet=%d",n,itemDrawOrder[n],b->visible,b->drawGroup,b->animator.animationID,b->animator.frameID,b->animator.frameCount,f?f->width:0,f?f->height:0,f?f->sheetID:-1);logLine(line);}}
static DragAudit dragAuditFor(int cls){
#define AUDIT(n) if(n&&cls==n->classID)return (DragAudit){cls,n##_Update,sizeof(Entity##n),#n};
 AUDIT(Ring) AUDIT(ItemBox) AUDIT(StarPost) AUDIT(CheckerBall) AUDIT(Motobug) AUDIT(BuzzBomber) AUDIT(Crabmeat) AUDIT(Newtron) AUDIT(Splats) AUDIT(Chopper) AUDIT(Batbrain) AUDIT(Spring) AUDIT(Spikes) AUDIT(Platform) AUDIT(SpecialRing) AUDIT(CircleBumper) AUDIT(WallBumper) AUDIT(SpeedBooster) AUDIT(HandLauncher) AUDIT(Grabber) AUDIT(Spiny) AUDIT(Canista) AUDIT(MicDrop) AUDIT(Blaster) AUDIT(Technosqueek) AUDIT(Woodrow) AUDIT(Dango) AUDIT(Kabasira) AUDIT(Blastoid) AUDIT(Vultron) AUDIT(Octus) AUDIT(Fireworm) AUDIT(MatryoshkaBom) AUDIT(FlasherMKII)
#undef AUDIT
 return (DragAudit){0};
}
static void auditUpdate(Entity*e,void(*update)(void)){
 Entity*saved=SceneInfo->entity;uint16 slot=SceneInfo->entitySlot;SceneInfo->entity=e;SceneInfo->entitySlot=RSDK.GetEntitySlot(e);update();SceneInfo->entity=saved;SceneInfo->entitySlot=slot;
}
static void woodrowVariantChecks(void){
 int ok=1,drops=0;const int offsets[]={-41,-13,39};
 for(int variant=0;variant<2;variant++)for(int flip=0;flip<2;flip++){
  clearItems();resetPlayer();EntityPlayer*p=player();p->position=(Vector2){fixed(300),fixed(580)};p->blinkTimer=60000;
  EntityWoodrow*w=CREATE_ENTITY(Woodrow,NULL,fixed(300),fixed(460));w->desktopTree=!variant;w->direction=flip?FLIP_X:FLIP_NONE;w->state=Woodrow_State_Idle;w->bombFallDelay=1;w->moveDelay=80;
  int count=0;
  for(int tick=0;tick<=240;tick++){
   w->rangeMask=2;auditUpdate((Entity*)w,Woodrow_Update);
   int found=0;
   for(int slot=TEMPENTITY_START;slot<ENTITY_COUNT;slot++){
    EntityWoodrow*b=RSDK_GET_ENTITY(slot,Woodrow);if(b->classID!=Woodrow->classID||b->state!=Woodrow_State_Bomb)continue;
    int offset=offsets[count%3]*(flip?-1:1);
    ok&=tick==count*60&&b->position.x==fixed(300+offset)&&b->position.y==fixed(348)&&b->visible&&b->active==ACTIVE_NORMAL;
    b->classID=0;count++;drops++;found++;
   }
   ok&=found==(tick%60==0);
  }
  ok&=count==5;
 }
 clearItems();resetPlayer();char line[160];snprintf(line,sizeof(line),"WOODROW VARIANTS passed=%d variants=2 directions=2 drops=%d anchorsAndTiming=1",ok,drops);logLine(line);
}
static void woodrowBombDamageChecks(void){
 woodrowVariantChecks();
 clearItems();resetPlayer();EntityPlayer*p=player();p->blinkTimer=p->invincibleTimer=0;p->rings=10;p->state=Player_State_Air;p->position=(Vector2){fixed(300),fixed(160)};p->velocity=(Vector2){0,0};
 EntityWoodrow*b=CREATE_ENTITY(Woodrow,INT_TO_VOID(true),fixed(300),fixed(160));int visible=b->visible&&b->active==ACTIVE_NORMAL&&b->drawGroup==Zone->objectDrawGroup[1]&&b->animator.frames&&b->animator.frameCount==4;
 auditUpdate((Entity*)b,Woodrow_Update);int hurts=p->rings==0&&b->classID==0;clearItems();resetPlayer();char line[140];snprintf(line,sizeof(line),"WOODROW BOMB CHECKS passed=%d visibleSetup=%d damageAndExplosion=%d",visible&&hurts,visible,hurts);logLine(line);
}
static int auditDrag(Entity*e,int dx,int dy){
 itemPickCount=0;itemDrawOrder[RSDK.GetEntitySlot(e)]=0;int x=e->position.x>>16,y=e->position.y>>16;
 recordItemBounds(e,x-8,y-8,x+8,y+8);int ok=grabItemAt(x,y)&&Desktop_ItemHeld(e);
 moveHeldItem(x+dx,y+dy);return ok;
}
static void dragRegressionChecks(void){
 spawnStressSilent=1;clearItems();removeBosses();removeOpponent();setBuddy(0);resetPlayer();stopRandomSpawns(-1);
 EntityPlayer*p=player();p->position=(Vector2){fixed(worldW-40),fixed(40)};p->blinkTimer=60000;
 int cases=0,passed=0,types=0;Entity*saved=SceneInfo->entity;uint16 savedSlot=SceneInfo->entitySlot;
 for(int index=0;index<DebugMode->itemCount;index++){
  DragAudit a=dragAuditFor(DebugMode->classIDs[index]);if(!a.classID)continue;types++;
  for(int variant=0;variant<randomVariantCount(index);variant++){
   clearItems();spawnVariant(index,variant,180,140);Entity*e=NULL;
   for(int n=TEMPENTITY_START;n<ENTITY_COUNT;n++)if(RSDK_GET_ENTITY_GEN(n)->classID==a.classID){e=RSDK_GET_ENTITY_GEN(n);break;}
   int ok=e!=NULL;if(e){
    // Newtron stays invisible until approached; exercise its native reveal first.
    if(a.classID==Newtron->classID){p->position=e->position;p->position.x+=fixed(48);for(int n=0;n<66;n++)auditUpdate(e,a.update);p->position=(Vector2){fixed(worldW-40),fixed(40)};}
    // Warm the real state machine before picking up an object already in motion.
    for(int n=0;n<4&&e->classID==a.classID;n++)auditUpdate(e,a.update);
    Vector2 pos=e->position,vel=e->velocity;int ground=e->groundVel;unsigned char before[0x800];ok&=a.size<=sizeof(before);
    memcpy(before,e,a.size);ok&=auditDrag(e,64,24);
    unsigned char held[0x800];memcpy(held,e,a.size);if(a.classID==Platform->classID&&((EntityPlatform*)e)->type==PLATFORM_LINEAR)((EntityPlatform*)held)->rotation--;auditUpdate(e,a.update);ok&=!memcmp(held,e,a.size);if(a.classID==Platform->classID&&((EntityPlatform*)e)->type==PLATFORM_LINEAR)e->rotation++;
    int loose=a.classID==ItemBox->classID||a.classID==CheckerBall->classID;
    if(!loose)ok&=e->velocity.x==vel.x&&e->velocity.y==vel.y&&e->groundVel==ground;
    moveHeldItem((pos.x>>16),(pos.y>>16));translateItem(e,pos.x-e->position.x,pos.y-e->position.y);dragItemSlot=-1;
    // All private script data must survive a round trip, including patrol bounds.
    if(!loose&&a.classID!=SpecialRing->classID&&a.classID!=HandLauncher->classID)ok&=!memcmp(before,e,a.size);
    if(a.classID==Woodrow->classID){EntityWoodrow*w=(EntityWoodrow*)e;ok&=w->distUp<w->distDown;}
    for(int n=0;n<8&&e->classID==a.classID;n++)auditUpdate(e,a.update);
   }
   cases++;passed+=ok;char line[150];snprintf(line,sizeof(line),"DRAG CASE name=%s variant=%d passed=%d",a.name,variant,ok);logLine(line);
  }
 }
 clearItems();SceneInfo->entity=saved;SceneInfo->entitySlot=savedSlot;resetPlayer();char line[130];snprintf(line,sizeof(line),"DRAG AUDIT passed=%d cases=%d successful=%d menuEntries=%d",passed==cases,cases,passed,types);logLine(line);
}
static void enemyMotionChecks(void){
 clearItems();resetPlayer();player()->position=(Vector2){fixed(worldW-40),fixed(20)};player()->blinkTimer=60000;
 EntityGrabber*g=CREATE_ENTITY(Grabber,NULL,fixed(220),fixed(150));auditUpdate((Entity*)g,Grabber_Update);int start=g->position.x;int held=auditDrag((Entity*)g,80,32);dragItemSlot=-1;int moved=g->position.x;
 for(int n=0;n<40;n++)auditUpdate((Entity*)g,Grabber_Update);int grabber=held&&g->position.x!=moved&&g->velocity.x!=0&&abs(g->startPos.x-fixed(300))<fixed(1);
 clearItems();EntityCanista*c=CREATE_ENTITY(Canista,NULL,fixed(220),fixed(160));int minY=c->position.y,maxY=minY;
 for(int n=0;n<700;n++){auditUpdate((Entity*)c,Canista_Update);minY=MIN(minY,c->position.y);maxY=MAX(maxY,c->position.y);}
 int canista=maxY-minY>=fixed(64);int oldRange=maxY-minY;held=auditDrag((Entity*)c,80,24);dragItemSlot=-1;minY=maxY=c->position.y;
 for(int n=0;n<700;n++){auditUpdate((Entity*)c,Canista_Update);minY=MIN(minY,c->position.y);maxY=MAX(maxY,c->position.y);}
 canista&=held&&maxY-minY>=fixed(64);
 clearItems();int index=-1;for(int n=0;n<DebugMode->itemCount;n++)if(DebugMode->classIDs[n]==Woodrow->classID)index=n;spawnVariant(index,0,220,160);EntityWoodrow*w=NULL;for(int n=TEMPENTITY_START;n<ENTITY_COUNT;n++)if(RSDK_GET_ENTITY_GEN(n)->classID==Woodrow->classID){w=RSDK_GET_ENTITY(n,Woodrow);break;}
 int woodrow=w&&w->distUp==fixed(112)&&w->distDown==fixed(208);if(w){auditUpdate((Entity*)w,Woodrow_Update);held=auditDrag((Entity*)w,80,24);dragItemSlot=-1;woodrow&=held&&w->distUp==fixed(136)&&w->distDown==fixed(232);w->state=Woodrow_State_Idle;w->rangeMask=2;w->bombFallDelay=1;auditUpdate((Entity*)w,Woodrow_Update);int bombs=0;for(int n=TEMPENTITY_START;n<ENTITY_COUNT;n++){EntityWoodrow*b=RSDK_GET_ENTITY(n,Woodrow);if(b->classID==Woodrow->classID&&b->state==Woodrow_State_Bomb&&b->animator.frames)bombs++;}woodrow&=bombs==1;}
 clearItems();resetPlayer();char line[180];snprintf(line,sizeof(line),"ENEMY MOTION passed=%d grabberPatrol=%d canistaPatrol=%d rangeBefore=%d rangeAfter=%d woodrowBomb=%d",grabber&&canista&&woodrow,grabber,canista,oldRange>>16,(maxY-minY)>>16,woodrow);logLine(line);
}
static void draggedSpringLaunchChecks(void){
 clearItems();resetPlayer();int passed=0;
 for(int type=0;type<6;type++){
  EntitySpring*s=CREATE_ENTITY(Spring,INT_TO_VOID(type),fixed(200),fixed(160));Vector2 launch=s->velocity;
  int ok=auditDrag((Entity*)s,80,24);dragItemSlot=-1;EntityPlayer*p=player();p->position=s->position;p->velocity=(Vector2){fixed(3),fixed(3)};p->groundVel=0;p->onGround=false;p->state=Player_State_Air;p->collisionMode=CMODE_FLOOR;p->tileCollisions=TILECOLLISION_DOWN;
  if(type<2)p->position.y-=fixed(26);else if(type<4){p->position.x+=fixed(15);p->velocity.x=-fixed(3);}
  auditUpdate((Entity*)s,Spring_Update);ok&=s->velocity.x==launch.x&&s->velocity.y==launch.y;
  if(type<2)ok&=p->velocity.y==launch.y;else if(type<4)ok&=p->velocity.x==launch.x||p->groundVel==launch.x;else ok&=p->velocity.x==launch.x&&p->velocity.y==launch.y;
  passed+=ok;char line[150];snprintf(line,sizeof(line),"DRAG SPRING type=%d passed=%d launch=%d,%d player=%d,%d",type,ok,launch.x,launch.y,p->velocity.x,p->velocity.y);logLine(line);clearItems();resetPlayer();
 }
 char line[100];snprintf(line,sizeof(line),"DRAG SPRINGS passed=%d variants=6 successful=%d",passed==6,passed);logLine(line);
}
static void taskbarItemChecks(void){
 clearItems();int oldFollow=itemsFollowTaskbar,oldSolid=windowCollision,oldCount=surfaceCount;Surface oldSurfaces[256];memcpy(oldSurfaces,surfaces,sizeof(surfaces));
 windowCollision=1;surfaceCount=1;memset(surfaces,0,sizeof(surfaces));surfaces[0].l=0;surfaces[0].rgt=worldW;surfaces[0].t=worldH-40;surfaces[0].b=worldH;surfaces[0].taskbar=1;desktopBarCount=0;memset(barMounts,0,sizeof(barMounts));
 EntitySpring*s=CREATE_ENTITY(Spring,NULL,fixed(120),fixed(worldH-8));int slot=RSDK.GetEntitySlot(s);itemDrawOrder[slot]=1;itemBounds[slot]=(RECT){104,worldH-16,136,worldH};itemsFollowTaskbar=0;desktopObjectFeatures();int off=s->position.y==fixed(worldH-8);
 itemsFollowTaskbar=1;desktopObjectFeatures();int on=s->position.y==fixed(worldH-48);surfaces[0].t=worldH-20;desktopObjectFeatures();int follows=s->position.y==fixed(worldH-28);itemsFollowTaskbar=0;surfaces[0].t=worldH-60;desktopObjectFeatures();off&=s->position.y==fixed(worldH-28);
 char original[MAX_PATH];strcpy(original,settingsFile);GetFullPathNameA("taskbar-option-check.ini",MAX_PATH,settingsFile,NULL);int oldTest=testMode;testMode=0;saveOption("ItemsFollowTaskbar",1);int persists=GetPrivateProfileIntA("Desktop","ItemsFollowTaskbar",0,settingsFile)==1;saveOption("ItemsFollowTaskbar",0);persists&=GetPrivateProfileIntA("Desktop","ItemsFollowTaskbar",1,settingsFile)==0;DeleteFileA(settingsFile);strcpy(settingsFile,original);testMode=oldTest;
 itemsFollowTaskbar=oldFollow;windowCollision=oldSolid;surfaceCount=oldCount;memcpy(surfaces,oldSurfaces,sizeof(surfaces));desktopBarCount=0;memset(barMounts,0,sizeof(barMounts));clearItems();char line[170];snprintf(line,sizeof(line),"TASKBAR ITEMS passed=%d disabledStaysPut=%d enabledFollows=%d movingFollows=%d persistence=%d",off&&on&&follows&&persists,off,on,follows,persists);logLine(line);
}
static void editorOverlapFileChecks(void){
 editorClearAll();editorPlace(6,0,200,200);uint8*first=malloc(editorBytes),*second=malloc(editorBytes);if(!first||!second){free(first);free(second);logLine("EDITOR OVERLAP FILE passed=0 allocation=0");return;}
 memcpy(first,editorData(),editorBytes);editorPlace(6,0,200,200);memcpy(second,editorData(),editorBytes);int stacked=memcmp(first,second,editorBytes)!=0;
 editorUndoLast();int undo=!memcmp(first,editorData(),editorBytes);editorPlace(6,0,200,200);memcpy(second,editorData(),editorBytes);editorFile(0);editorClearAll();editorFile(1);int saved=!memcmp(second,editorData(),editorBytes);
 FILE*f=fopen("test-level.bin","wb");int zero=0;if(f){fwrite("DMBLD002",1,8,f);fwrite(&editorPreviousBytes,4,1,f);fwrite(first,1,editorPreviousBytes,f);fwrite(&zero,4,1,f);fclose(f);}editorClearAll();editorFile(1);int legacy=editorPreviousBytes>0&&!memcmp(first,editorData(),editorPreviousBytes);
 editorClearAll();remove("test-level.bin");free(first);free(second);char line[180];snprintf(line,sizeof(line),"EDITOR OVERLAP FILE passed=%d stacked=%d undo=%d saveLoad=%d legacy11=%d bytes=%d previous=%d",stacked&&undo&&saved&&legacy,stacked,undo,saved,legacy,editorBytes,editorPreviousBytes);logLine(line);
}
