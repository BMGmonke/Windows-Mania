static int editorOverlapCheckFlags;static uint32 editorOverlapCheckPixels;static uint32 editorOverlapScreen;
extern "C" __declspec(dllexport) uint32 Desktop_EditorOverlapScreen(){return editorOverlapScreen;}
extern "C" __declspec(dllexport) uint32 Desktop_EditorOverlapCheckPixels(){return editorOverlapCheckPixels;}
extern "C" __declspec(dllexport) int Desktop_EditorOverlapCheckFlags(){return editorOverlapCheckFlags;}
extern "C" __declspec(dllexport) int Desktop_EditorOverlapChecks(){
 auto*savedScreen=currentScreen;currentScreen=&screens[0];auto saved=std::make_unique<EditorWorld>(world);int act=currentAct;auto savedClean=cleanBank;bool ok=loadAct(0);if(!ok){currentScreen=savedScreen;return 0;}currentAct=0;
 cleanBank=std::make_shared<EditorBank>(*acts[0].bank);auto&b=*cleanBank;
 for(int y=0;y<16;y++)for(int x=0;x<16;x++){b.pixels[900*256+y*16+x]=2;b.pixels[901*256+y*16+x]=x>=8?3:0;}
 b.palette[2]=0xF800;b.palette[3]=0x001F;
 for(int p=0;p<2;p++)for(int flip=0;flip<4;flip++)for(int t=900;t<=901;t++){auto&m=b.masks[p][t+flip*1024];for(int x=0;x<16;x++){m.floorMasks[x]=t==900?0:8;m.roofMasks[x]=15;m.lWallMasks[x]=0;m.rWallMasks[x]=15;}b.info[p][t+flip*1024]={0,192,64,128,0};}
 EditorStamp lower;lower.w=lower.h=2;lower.bankCode=128;lower.name="Overlap test lower";lower.tiles[0].assign(4,0xF000|900);lower.tiles[1].assign(4,65535);
 EditorStamp upper=lower;upper.name="Overlap test upper";upper.tiles[0].assign(4,65535);upper.tiles[0][0]=0xF000|901;
 int n=acts[0].stamps.size();acts[0].stamps.push_back(lower);acts[0].stamps.push_back(upper);
 auto countOwner=[&](int owner){int count=0;for(int l=0;l<2;l++)for(int c=0;c<16384;c++)eachCellTile(l,c,[&](uint16 t,uint8 a,uint16 o,uint8 h){count+=o==owner;return true;});return count;};
 auto occupied=[&](){int count=0;for(auto&x:world.overlaps)count+=x.owner!=0;return count;};
 Desktop_EditorClear();Desktop_EditorPaint(n,10,10);int first=world.nextOwner;Desktop_EditorPaint(n+1,10,10);int second=world.nextOwner;
 bool retained=countOwner(first)==4&&countOwner(second)==1&&occupied()==1&&Desktop_EditorOwnerAt(169,161)==second&&Desktop_EditorOwnerAt(161,161)==first;
 int bounds[4];Desktop_EditorRender(bounds);editorOverlapScreen=(currentScreen->size.x<<16)|currentScreen->size.y;editorOverlapCheckPixels=((uint32)currentScreen->frameBuffer[161*currentScreen->pitch+161]<<16)|currentScreen->frameBuffer[161*currentScreen->pitch+169];bool render=currentScreen->frameBuffer[161*currentScreen->pitch+161]==0xF800&&currentScreen->frameBuffer[161*currentScreen->pitch+169]==0x001F;
 int floor=0,angle=0,flags=0;TileInfo info;bool collision=Desktop_EditorFloor(169,159,175,0,&floor,&angle)&&floor==160&&classicPixel(0,169,161,0,&info,&flags);
 auto snapshot=std::make_unique<EditorWorld>(world);Desktop_EditorClear();world=*snapshot;Desktop_EditorRefresh();bool reload=countOwner(first)==4&&countOwner(second)==1&&occupied()==1;
 bool drag=Desktop_EditorDragBegin(169,161)==second;Desktop_EditorDragMove(185,161);Desktop_EditorDragEnd();drag&=countOwner(first)==4&&countOwner(second)==1&&Desktop_EditorOwnerAt(185,161)==second&&occupied()==1;
 bool erase=Desktop_EditorEraseAt(185,161)&&countOwner(second)==0&&countOwner(first)==4&&occupied()==0&&Desktop_EditorOwnerAt(185,161)==first;
 world=*snapshot;editorRevision++;rigsDirty=true;overlapRevision=0;for(int i=0;i<50;i++){ok&=Desktop_EditorDragBegin(169,161)==second;Desktop_EditorDragMove(185,161);Desktop_EditorDragMove(169,161);Desktop_EditorDragEnd();}bool repeat=countOwner(first)==4&&countOwner(second)==1&&occupied()==1;
 // Undo uses the same raw snapshot as layout persistence.
 world=*snapshot;editorRevision++;rigsDirty=true;overlapRevision=0;bool undo=Desktop_EditorOwnerAt(169,161)==second&&countOwner(first)==4;
 acts[0].stamps.resize(n);cleanBank=savedClean;world=*saved;currentAct=act;editorRevision++;rigsDirty=true;overlapRevision=0;rampRigs.clear();
 currentScreen=savedScreen;editorOverlapCheckFlags=ok|(retained<<1)|(render<<2)|(collision<<3)|(reload<<4)|(drag<<5)|(erase<<6)|(repeat<<7)|(undo<<8);return editorOverlapCheckFlags==511;
}
