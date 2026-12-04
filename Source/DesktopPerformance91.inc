// Compare the optimized presentation against the original per-pixel formula,
// including clipping, fades, repeat rows, tile boundaries and empty regions.
static int performance91Test(void){
 if(!testMode)return 0;
 removeBosses();removeOpponent();setBuddy(0);resetPlayer();
 int tilesOK=1,pixelsOK=1,emptyOK=1,nativeOK=1,cases=0;
 int cols=(physicalW+511)/512,total=cols*((physicalH+511)/512);
 if(testNativePresentation&&total<=128){
  for(int stage=0;stage<6;stage++){
   clearFrame();
   int left=stage==0?10:stage==1?(int)(505/scaleX):stage==2?worldW-22:stage==3?worldW/2:0;
   int top=stage==2?worldH-24:stage==3?worldH/2:8;
   int right=MIN(worldW,left+(stage==4?worldW:stage==3?48:30)),bottom=MIN(worldH,top+(stage==4?worldH:50));
   if(stage!=5){
    for(int y=top;y<bottom;y++)for(int x=left;x<right;x++)ScreenInfo->frameBuffer[y*ScreenInfo->pitch+x]=((x+y)&1)?0xFFFF:0x07E0;
    markSpriteTiles(left,top,right,bottom);
   }
   presentSpriteTiles();
   for(int tile=0;tile<total;tile++){
    if(stage==5){emptyOK&=!visibleSpriteTiles[tile];continue;}
    if(!visibleSpriteTiles[tile])continue;
    RECT*r=&spriteTileBounds[tile],actual;GetWindowRect(spriteWindows[tile+1],&actual);
    tilesOK&=actual.left==originX+testDisplayOffsetX+r->left&&actual.top==originY+r->top&&actual.right-actual.left==r->right-r->left&&actual.bottom-actual.top==r->bottom-r->top;
    tilesOK&=r->left>=tile%cols*512&&r->right<=MIN(physicalW,(tile%cols+1)*512)&&r->top>=tile/cols*512&&r->bottom<=MIN(physicalH,(tile/cols+1)*512);
    for(int y=r->top;y<r->bottom;y++)for(int x=r->left;x<r->right;x++){
     int sy=CLAMP((int)(y/scaleY),0,worldH-1),n=sy*ScreenInfo->pitch+xSamples[x];
     pixelsOK&=pixels[y*physicalW+x]==compositePixel(n,ScreenInfo->frameBuffer[n]);
    }
   }
   // Every nontransparent reference pixel must be inside a visible crop.
   if(stage!=5)for(int y=MAX(0,(int)floor(top*scaleY));y<MIN(physicalH,(int)ceil(bottom*scaleY));y++)for(int x=MAX(0,(int)floor(left*scaleX));x<MIN(physicalW,(int)ceil(right*scaleX));x++){
    int sy=CLAMP((int)(y/scaleY),0,worldH-1),n=sy*ScreenInfo->pitch+xSamples[x];if(!(compositePixel(n,ScreenInfo->frameBuffer[n])>>24))continue;
    int tile=y/512*cols+x/512;RECT*r=&spriteTileBounds[tile];tilesOK&=visibleSpriteTiles[tile]&&x>=r->left&&x<r->right&&y>=r->top&&y<r->bottom;
   }
  }
 }
 NativeBossBridge*bridge=calloc(1,sizeof(*bridge));NativeBossBridge*saved=nativeBossParent;
 if(bridge){
  nativeBossParent=bridge;bridge->sequence=1;bridge->width=64;bridge->height=48;
  for(int n=0;n<64*48;n++)bridge->pixels[0][n]=(n&1)?0x07E0:0xFFFF;
  for(int zoom=1;zoom<=2;zoom++)for(int clip=0;clip<3;clip++)for(int fade=0;fade<2;fade++){
   clearFrame();boss.kind=bridge->kind=zoom==2?23:27;boss.finish=0;boss.entryTicks=fade?8:24;
   int l=clip==0?30:clip==1?-20:worldW-32,t=clip==2?worldH-24:20;bossWindowRect=(RECT){l,t,l+64*zoom,t+48*zoom};
   nativeBossDraw();int alpha=boss.entryTicks*255/24;
   for(int y=-3;y<48*zoom+3;y++)for(int x=-3;x<64*zoom+3;x++){
    int sx=l+x,sy=t+y;if(sx<0||sy<0||sx>=worldW||sy>=worldH)continue;
    uint16 c=x<0||y<0||x>=64*zoom||y>=48*zoom?0x52AA:bridge->pixels[0][y/zoom*64+x/zoom];
    if(alpha<255){uint32 rgb=colors565[c];int r=((rgb>>16)&255)*alpha/255,g=((rgb>>8)&255)*alpha/255,b=(rgb&255)*alpha/255;c=(r>>3)<<11|(g>>2)<<5|(b>>3);}
    nativeOK&=ScreenInfo->frameBuffer[sy*ScreenInfo->pitch+sx]==c;
   }cases++;
  }
  nativeBossParent=saved;free(bridge);
 }else nativeOK=0;
 boss.kind=0;boss.entryTicks=0;nativeBossReceived=0;clearFrame();
 char line[220];snprintf(line,sizeof(line),"PERFORMANCE91 realPresentation=%d cropCoverage=%d cropGeometry=%d pixelExact=%d emptyTilesHidden=%d nativeCases=%d nativePixelExact=%d",testNativePresentation,tilesOK,tilesOK,pixelsOK,emptyOK,cases,nativeOK);logLine(line);return 1;
}
