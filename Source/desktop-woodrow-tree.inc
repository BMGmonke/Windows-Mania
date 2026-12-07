// The original PSZ2 tree used by the Woodrow at (9033,2656), loaded from the
// player's own game data. Only the tree is drawn; the surrounding stage is omitted.
static EditorStamp woodrowTree,woodrowTrunk;static bool woodrowTreeLoaded;
static bool loadWoodrowTree(){
 if(woodrowTreeLoaded)return true;if(!loadAct(9))return false;auto layers=readScene(acts[9]);SourceLayer*low=nullptr,*high=nullptr;
 for(auto&l:layers){if(l.name=="FG Low")low=&l;else if(l.name=="FG High")high=&l;}if(!low)return false;
 woodrowTree=extract(low,high,561,157,7,10);woodrowTrunk=extract(low,high,564,165,1,1);
 // The bottom-right six tiles belong to the next tree in the retail scene.
 for(int l=0;l<2;l++)for(int yy=8;yy<10;yy++)for(int xx=4;xx<7;xx++)woodrowTree.tiles[l][xx+yy*7]=65535;
 woodrowTreeLoaded=true;return true;
}
extern "C" __declspec(dllexport) int Desktop_WoodrowTreeDraw(int x,int y,int flipped,int floor,int*out){
 if(!loadWoodrowTree())return 0;auto&b=*acts[9].bank;int left=flipped?x-55:x-57,top=y-144,trunkX=flipped?x-7:x-9;
 for(int yy=y+16;yy<floor;yy+=16)for(int l=0;l<2;l++){uint16 t=woodrowTrunk.tiles[l][0];drawTile(b,flipped&&t!=65535?t^1024:t,trunkX,yy);}
 for(int l=0;l<2;l++)for(int yy=0;yy<woodrowTree.h;yy++)for(int xx=0;xx<woodrowTree.w;xx++){uint16 t=woodrowTree.tiles[l][xx+yy*woodrowTree.w];drawTile(b,flipped&&t!=65535?t^1024:t,left+(flipped?woodrowTree.w-1-xx:xx)*16,top+yy*16);}
 out[0]=left;out[1]=top;out[2]=left+112;out[3]=std::max(y+16,floor);return 1;
}
