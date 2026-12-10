extern "C" void Desktop_BackgroundPresent();
extern "C" void Desktop_SetSoundEnabled(int);
extern "C" void Desktop_NativeBossPresent();
#if defined(DESKTOP_ANDROID)
#include "Android/DesktopAndroidPlatform.h"
void RenderDevice::CopyFrameBuffer()
{
    if (ScreenInfo && ScreenInfo->frameBuffer)
        WMAndroid_PresentFrame((const uint16_t *)ScreenInfo->frameBuffer,
            ScreenInfo->size.x, ScreenInfo->size.y, ScreenInfo->pitch);
}
#else
#if defined(DESKTOP_ANDROID)
void RenderDevice::CopyFrameBuffer() {}
#else
void RenderDevice::CopyFrameBuffer(){Desktop_NativeBossPresent();Desktop_BackgroundPresent();}
#endif
#endif
static LARGE_INTEGER desktopFrequency;
static double desktopNextFrame, desktopFrameTicks;
static bool desktopTimerPeriod;
static uint16 desktopSheetPalettes[SURFACE_COUNT][256];
static bool desktopSheetPaletteValid[SURFACE_COUNT];
static uint16 desktopSavedPalette[PALETTE_BANK_COUNT][256];
extern "C" void Desktop_CaptureSpritePalette(uint16 id,const uint32*palette){
    if(id>=SURFACE_COUNT || !palette)return;
    for(int c=0;c<256;c++){uint32 rgb=palette[c];desktopSheetPalettes[id][c]=RGB888_TO_RGB565((rgb>>16)&255,(rgb>>8)&255,rgb&255);}
    desktopSheetPaletteValid[id]=true;
}
extern "C" __declspec(dllexport) int Desktop_BeginSpritePalette(const void*value){
    const Animator*anim=(const Animator*)value;if(!anim || !anim->frames || anim->frameID<0 || anim->frameID>=anim->frameCount)return false;
    int sheet=anim->frames[anim->frameID].sheetID;if(sheet>=SURFACE_COUNT || !desktopSheetPaletteValid[sheet])return false;
    memcpy(desktopSavedPalette,fullPalette,sizeof(desktopSavedPalette));
    for(int b=0;b<PALETTE_BANK_COUNT;b++)memcpy(fullPalette[b],desktopSheetPalettes[sheet],256*sizeof(uint16));
    return true;
}
extern "C" __declspec(dllexport) void Desktop_EndSpritePalette(){memcpy(fullPalette,desktopSavedPalette,sizeof(desktopSavedPalette));}
// Boss flash/restore routines refer to their own stage banks. A player's skin,
// whites and secondary colors must instead come from that player's retail sheet.
// Keep the dynamic primary ramp, including super-form blending, intact.
extern "C" __declspec(dllexport) int Desktop_BeginCharacterPalette(const void*value,int index){
    if(!Desktop_BeginSpritePalette(value))return false;
    if(index>=0&&index+6<=256)for(int b=0;b<PALETTE_BANK_COUNT;b++)memcpy(&fullPalette[b][index],&desktopSavedPalette[0][index],6*sizeof(uint16));
    return true;
}
extern "C" __declspec(dllexport) uint16 Desktop_EnsureItemSound(const char*path){
 uint16 id=GetSfx(path);if(id!=(uint16)-1)return id;
 FileInfo f;InitFileInfo(&f);char full[256];snprintf(full,sizeof(full),"Data/SoundFX/%s",path);
 if(!LoadFile(&f,full,FMODE_RB))return (uint16)-1;CloseFile(&f);
 LoadSfx((char*)path,4,SCOPE_STAGE);return GetSfx(path);
}
// Fixtures that advance several native ticks inside one command must rebuild
// the same active-class lists that ProcessObjects normally rebuilds each tick.
extern "C" __declspec(dllexport) void Desktop_TestRefreshEntities(){
 char flag[8];if(!GetEnvironmentVariableA("DESKTOP_MANIA_TEST",flag,sizeof(flag)))return;
 for(int g=0;g<TYPEGROUP_COUNT;g++)typeGroups[g].entryCount=0;
 for(int s=0;s<ENTITY_COUNT;s++){Entity*e=&objectEntityList[s];if(!e->classID||e->classID>=TYPE_COUNT||e->active==ACTIVE_NEVER||!e->interaction)continue;e->inRange=true;
  typeGroups[GROUP_ALL].entries[typeGroups[GROUP_ALL].entryCount++]=s;typeGroups[e->classID].entries[typeGroups[e->classID].entryCount++]=s;
  if(e->group>=TYPE_COUNT&&e->group<TYPEGROUP_COUNT)typeGroups[e->group].entries[typeGroups[e->group].entryCount++]=s;
 }
}
extern "C" __declspec(dllexport) int Desktop_AttachObject(const char*name,const char*folder){
    if(!strcmp(folder,"TMZ3")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Explosion3.wav","Stage/RocketJet.wav","TMZ3/Jump.wav","TMZ3/Land.wav","TMZ3/Repel.wav","TMZ3/Shield.wav","TMZ3/Shock.wav","TMZ3/Summon.wav","TMZ3/Missile.wav","TMZ3/ShinobiBlade.wav","TMZ3/ShinobiHit.wav","TMZ3/CupSwap.wav","TMZ3/BigLaser.wav","Stage/Impact2.wav","LRZ/RiderLaunch.wav","Stage/CannonFire.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}
    if(!strcmp(name,"LaundroMobile")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Button2.wav","HCZ/BigFan.wav","Global/Roll.wav","HCZ/Wash.wav","Stage/HullClose.wav","Stage/Push.wav","Stage/Fireball.wav","Stage/Button.wav","Stage/LedgeBreak3.wav","Stage/PimPom.wav","Stage/Rumble.wav","Stage/Impact6.wav","Stage/Splash.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}
    if(!strcmp(name,"MegaOctus")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","OOZ/OOZLaser.wav","OOZ/OOZBullet.wav","OOZ/Harpoon.wav","OOZ/OOZSurface.wav","OOZ/LaserSplash.wav","OOZ/OilSwim.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}
    if(!strcmp(name,"Drillerdroid")||!strcmp(name,"LRZRockPile")||!strcmp(name,"BuckwildBall")||!strcmp(name,"LavaGeyser")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","LRZ/Drill.wav","Stage/Impact4.wav","LRZ/DrillJump.wav","Stage/Targeting1.wav","LRZ/Sizzle.wav","Stage/Drop.wav","Stage/Fail.wav","Stage/Clang2.wav","Stage/LedgeBreak.wav","Stage/LedgeBreak3.wav","LRZ/LavaGeyser.wav","Stage/RockemSockem.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}
    if(!strcmp(name,"CrimsonEye")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","TMZ1/Hover.wav","TMZ1/Hover2.wav","TMZ1/Elevator.wav","Stage/Shot.wav","Stage/Beep4.wav","Stage/HullClose.wav","Stage/Button.wav","Stage/Impact5.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}
    if(!strcmp(name,"HeavyKing")||!strcmp(name,"KingClaw")||!strcmp(name,"KingAttack")){const char*paths[]={"Stage/Clack.wav","LRZ/WalkerLegs.wav","Stage/BossHit.wav","Stage/Impact2.wav","Stage/Impact5.wav","Stage/Impact6.wav","Stage/Explosion2.wav","PSZ/Freeze.wav","LRZ/KingCharge.wav","LRZ/RodPlant.wav","LRZ/RodShine.wav","LRZ/ElecOn.wav","LRZ/TwinCharge.wav","LRZ/LaserSweep.wav","LRZ/LaserErupt.wav","Stage/ElecPulse.wav","LRZ/TwinShot.wav","LRZ/ElecIdle.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}
    if(!strcmp(name,"DBTower")||!strcmp(name,"UberCaterkiller")||!strcmp(name,"Tornado")||!strcmp(name,"Hatterkiller")){const char*paths[]={"Stage/RocketJet.wav","Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Explosion3.wav","MSZ/SandSwim.wav","Stage/Bumper3.wav","MSZ/CaterJump.wav","Stage/Assemble.wav","Stage/RockemSockem.wav","Stage/Impact5.wav","Stage/Transform2.wav","Stage/PowerUp.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}
    if(!strcmp(name,"DiveEggman")||!strcmp(name,"ScrewMobile")||!strcmp(name,"Whirlpool")||!strcmp(name,"Water")){const char*paths[]={"HCZ/BigFan.wav","HCZ/EggMobile.wav","HCZ/Whirlpool.wav","Stage/Button2.wav","Stage/Impact5.wav","Stage/RockemSockem.wav","Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Splash.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}
    if(!strcmp(name,"CPZBoss")||!strcmp(name,"PuyoBean")||!strcmp(name,"PuyoAttack")){const char*paths[]={"Stage/Explosion2.wav","Puyo/Land.wav","Puyo/Rotate.wav","Puyo/Junk.wav","Puyo/Fall.wav","Puyo/Chain0.wav","Puyo/Chain1.wav","Puyo/Chain2.wav","Puyo/Chain3.wav","Puyo/Chain4.wav","Puyo/Chain5.wav","Puyo/Attack.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}

    if(!strcmp(name,"EggPistonsMKII")){const char*paths[]={"Stage/BossHit.wav","Stage/Wall.wav","Stage/Electrify.wav","Stage/Explosion2.wav","MMZ/Alarm.wav","Stage/LedgeBreak.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}

    if(!strcmp(name,"SpiderMobile")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Bumper.wav","FBZ/SpiderCharge.wav","FBZ/SpiderElecBall.wav","FBZ/SpiderFall.wav","FBZ/SpiderFlailing.wav","FBZ/SpiderHitGround.wav","FBZ/SpiderRecovery.wav","FBZ/Elevator.wav","Stage/HullClose.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}

    if(!strcmp(name,"BigSqueeze")||!strcmp(name,"Button")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","FBZ/Magnet.wav","FBZ/Orbinaut.wav","Stage/Rumble.wav","Stage/Button.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}
    if(!strcmp(name,"GigaMetal")||!strcmp(name,"MetalSonic")){const char*paths[]={"SSZ2/MSRoar.wav","Stage/Impact6.wav","SSZ2/MSTarget.wav","Stage/PimPom.wav","SSZ2/MSCannon.wav","SSZ2/MSTransform.wav","Stage/Transform2.wav","Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Explosion3.wav","SSZ2/MSFireball.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}
    if(!strcmp(name,"Shiversaw")||!strcmp(name,"Crate")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Explosion3.wav","Stage/Targeting1.wav","Stage/RocketJet.wav","Stage/WindowShatter.wav"};for(const char*path:paths)Desktop_EnsureItemSound(path);}
    if(!strcmp(name,"AmoebaDroid")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","CPZ/DroidGather.wav","CPZ/DroidBounce.wav","CPZ/DroidRelease.wav","Stage/Splash.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"MeterDroid")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","Global/Destroy.wav","OOZ/Toss.wav","Global/Grab.wav","OOZ/Valve.wav","OOZ/Wrench.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"GasPlatform")){const char*paths[]={"OOZ/GasPop.wav","Global/Spring.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Valve")&&GetSfx("Stage/Click.wav")== (uint16)-1)LoadSfx((char*)"Stage/Click.wav",4,SCOPE_STAGE);
    // External debug items do not load their original StageConfig sound bank.
    if(!strcmp(name,"CircleBumper")){const char*paths[]={"Stage/Bumper.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"WallBumper")){const char*paths[]={"TMZ1/Bouncer.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"SpeedBooster")){const char*paths[]={"Global/Spring.wav","Stage/SpeedBooster.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Grabber")){const char*paths[]={"Global/Grab.wav","Global/Destroy.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Spiny")){const char*paths[]={"Stage/Shot.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Canista")){const char*paths[]={"Stage/Pon.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"MicDrop")){const char*paths[]={"Stage/Electrify.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Woodrow")){const char*paths[]={"Stage/Explosion2.wav","PSZ/Peck.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Dango")){const char*paths[]={"Stage/Bumper3.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Kabasira")){const char*paths[]={"Stage/Pon.wav","Stage/Explosion2.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Blastoid")){const char*paths[]={"Stage/Shot.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Vultron")){const char*paths[]={"MSZ/Vultron.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Octus")){const char*paths[]={"Stage/Shot.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"MatryoshkaBom")){const char*paths[]={"Stage/Explosion.wav","Stage/Button2.wav","Stage/Pon.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"FlasherMKII")){const char*paths[]={"TMZ1/FlasherFlop.wav","TMZ1/FlasherZap.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(folder,"SSZ2")||!strcmp(name,"DDWrecker")){
        const char*common[]={"Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Explosion3.wav","Stage/Explosion4.wav","Stage/Rumble.wav","Stage/Jump2.wav","Global/SpecialRing.wav","Stage/Beep3.wav","Stage/Beep4.wav","Stage/RockemSockem.wav","Stage/Drop.wav","Stage/Impact2.wav","Stage/Assemble.wav","Stage/Rotate.wav","Stage/Sharp.wav"};
        const char*ssz[]={"SSZ2/SSJump.wav","SSZ2/SSDash.wav","SSZ2/SSBoost.wav","SSZ2/SSRebound.wav","SSZ2/SSArm.wav","SSZ2/MSElecPulse.wav","SSZ2/MSBall.wav","SSZ2/MSFireball.wav","SSZ2/MSShoot.wav","SSZ2/MSChargeFire.wav"};
        for(const char*path:common)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);
        if(!strcmp(folder,"SSZ2"))for(const char*path:ssz)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);
    }

    if(!strcmp(folder,"PSZ2")){
        const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","Stage/LedgeBreak.wav","Stage/WindowShatter.wav","PSZ/Freeze.wav","PSZ/ShinobiDefeat.wav","PSZ/ShinobiDropIn.wav","PSZ/ShinobiExplode.wav","PSZ/ShinobiGlitch.wav","PSZ/ShinobiJump.wav","PSZ/ShinobiParry.wav","PSZ/ShinobiSlash.wav","PSZ/ShinobiStick.wav","PSZ/ShinobiThrow.wav"};
        for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);
    }
    if(!strcmp(name,"HeavyMystic")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","MSZ/MagicBox.wav","Stage/Clack.wav","Stage/Impact3.wav","Stage/PowerDown.wav","Stage/Pon.wav","Stage/Drop.wav","Stage/Assemble.wav","MSZ/MysticPoof.wav","MSZ/MysticTwinkle.wav","MSZ/MysticHat.wav","MSZ/MysticHatNode.wav","MSZ/MysticBleeps.wav","MSZ/MysticAppearAct1.wav","MSZ/MysticTransform.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"HeavyRider")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","LRZ/RiderCharge.wav","LRZ/RiderLaunch.wav","LRZ/RiderSkid.wav","LRZ/RiderJump.wav","LRZ/RiderCheer.wav","Stage/Bumper3.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Flamethrower")){const char*paths[]={"Stage/Flame2.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"Gachapandora")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Unravel.wav","Stage/Pon.wav","Stage/Fireball.wav","MMZ/Giggle.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"DERobot")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Impact2.wav","Stage/Targeting1.wav","Stage/LedgeBreak.wav","Stage/Buzzsaw.wav","Stage/Drop.wav","Stage/Button2.wav","Stage/HullClose.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"WeatherMobile")||!strcmp(name,"WeatherTV")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","SPZ2/Cloud.wav","SPZ2/Lightning.wav","SPZ2/Sun.wav","SPZ2/Wind.wav","FBZ/Rain.wav","SPZ/TheBuzz.wav","SPZ2/CardAppear.wav","SPZ2/CardFlip.wav","SPZ2/CardSelected.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"HotaruHiWatt")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Zap.wav","SSZ1/HHWAppear.wav","SSZ1/HHWFlash.wav","SSZ1/HotaruLaser.wav","SSZ1/HotaruAppear.wav","SSZ1/HotaruFly.wav","SSZ1/HHWFlyUp.wav","SSZ1/HHWCharge.wav","SSZ1/HHWLaser.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"HeavyGunner")){const char*paths[]={"Stage/CannonFire.wav","Stage/RocketJet.wav","Stage/BossHit.wav","Stage/Explosion2.wav","Stage/Explosion3.wav","SPZ1/BazookaCharge.wav","SPZ1/BazookaThrow.wav","SPZ1/EggRoboFlyIn.wav","SPZ1/HeliWooshIn.wav","SPZ1/HeliWooshOut.wav","SPZ1/RocketFlip.wav","SPZ1/Rumble.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"PhantomKing")||!strcmp(name,"KleptoMobile")||!strcmp(name,"ERZStart")||!strcmp(name,"PKingAttack")){const char*paths[]={"Stage/BossHit.wav","Stage/Explosion2.wav","SSZ1/Flail.wav","Stage/Whack.wav","Stage/PowerUp.wav","Stage/RocketJet.wav","Stage/ElecPulse.wav","Stage/Clack.wav","ERZ/FlyIn.wav","Stage/HullClose.wav","Stage/Rumble.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    if(!strcmp(name,"PhantomRuby")){const char*paths[]={"Ruby/Attack1_L.wav","Ruby/Attack1_R.wav","Ruby/Attack2_L.wav","Ruby/Attack2_R.wav","Ruby/Attack3_L.wav","Ruby/Attack3_R.wav","Ruby/Attack4_L.wav","Ruby/Attack4_R.wav","Ruby/Attack5_L.wav","Ruby/Attack5_R.wav","Ruby/Attack6_L.wav","Ruby/Attack6_R.wav","Ruby/RedCube_L.wav","Ruby/RedCube_R.wav"};for(const char*path:paths)if(GetSfx(path)==(uint16)-1)LoadSfx((char*)path,4,SCOPE_STAGE);}
    int existing=FindObject(name);if(existing)return existing;
    if(sceneInfo.classCount>=TYPE_COUNT)return -1;
    RETRO_HASH_MD5(hash);GEN_HASH_MD5(name,hash);
    for(int i=0;i<objectClassCount;i++)if(HASH_MATCH_MD5(hash,objectClassList[i].hash)){
        ObjectClass*cls=&objectClassList[i];if(!cls->staticVars)return -1;
        int id=sceneInfo.classCount++;stageObjectIDs[id]=i;
        if(!*cls->staticVars){AllocateStorage((void**)cls->staticVars,cls->staticClassSize,DATASET_STG,true);
            if(!*cls->staticVars){sceneInfo.classCount--;return -1;}
#if RETRO_REV0U
            if(cls->staticLoad)cls->staticLoad(*cls->staticVars);
            else LoadStaticVariables((uint8*)*cls->staticVars,cls->hash,sizeof(Object));
#else
            LoadStaticVariables((uint8*)*cls->staticVars,cls->hash,sizeof(Object));
#endif
        }
        (*cls->staticVars)->classID=id;(*cls->staticVars)->active=ACTIVE_NORMAL;
        char savedFolder[sizeof(sceneInfo.listData[sceneInfo.listPos].folder)];
        memcpy(savedFolder,sceneInfo.listData[sceneInfo.listPos].folder,sizeof(savedFolder));
        snprintf(sceneInfo.listData[sceneInfo.listPos].folder,sizeof(savedFolder),"%s",folder);
        uint16 savedPalette[PALETTE_BANK_COUNT][256];memcpy(savedPalette,fullPalette,sizeof(savedPalette));
        if(cls->stageLoad)cls->stageLoad();
        memcpy(fullPalette,savedPalette,sizeof(savedPalette));memcpy(sceneInfo.listData[sceneInfo.listPos].folder,savedFolder,sizeof(savedFolder));
        return id;
    }
    return -1;
}
extern "C" __declspec(dllexport) const void *Desktop_GetSpriteFrame(const void *value){
    const Animator *anim=(const Animator*)value;
    return anim && anim->frames && anim->frameID>=0 && anim->frameID<anim->frameCount ? &anim->frames[anim->frameID] : nullptr;
}
bool RenderDevice::InitShaders(){shaderCount=1;return true;}
bool RenderDevice::Init(){
    if(!scanlines)scanlines=(ScanlineInfo*)calloc(SCREEN_XMAX>SCREEN_YSIZE?SCREEN_XMAX:SCREEN_YSIZE,sizeof(ScanlineInfo));
    static Display d={1920,1080,60};displayInfo.displays=&d;displayCount=1;
    d.width=GetSystemMetrics(SM_CXVIRTUALSCREEN);d.height=GetSystemMetrics(SM_CYVIRTUALSCREEN);
    viewSize={(float)d.width,(float)d.height};pixelSize={(float)videoSettings.pixWidth,SCREEN_YSIZE};textureSize={SCREEN_XMAX,SCREEN_YSIZE};
    videoSettings.windowState=WINDOWSTATE_ACTIVE;videoSettings.screenCount=1;engine.inFocus=1;
    if(!getenv("DESKTOP_MANIA_BACKGROUND"))InitInputDevices();else {SetScreenSize(0,424,240);Desktop_SetSoundEnabled(0);}AudioDevice::Init();return true;
}
bool RenderDevice::ProcessEvents(){
    MSG m;ULONGLONG until=GetTickCount64()+4;int count=0;while(count++<256&&PeekMessage(&m,NULL,0,0,PM_REMOVE)){if(m.message==WM_QUIT){isRunning=false;break;}TranslateMessage(&m);DispatchMessage(&m);if(!(count&31)&&GetTickCount64()>=until)break;}return true;
}
void RenderDevice::InitFPSCap(){
    QueryPerformanceFrequency(&desktopFrequency);LARGE_INTEGER now;QueryPerformanceCounter(&now);
    desktopNextFrame=(double)now.QuadPart;
    // Mania physics always advances at 60 Hz; the shell can present at 30 Hz.
    desktopFrameTicks=(double)desktopFrequency.QuadPart/60.0;
    desktopTimerPeriod=timeBeginPeriod(1)==TIMERR_NOERROR;
}
bool RenderDevice::CheckFPSCap(){
    LARGE_INTEGER now;QueryPerformanceCounter(&now);
    if((double)now.QuadPart<desktopNextFrame){Sleep(1);return false;}return true;
}
void RenderDevice::UpdateFPSCap(){
    LARGE_INTEGER now;QueryPerformanceCounter(&now);
    desktopNextFrame+=desktopFrameTicks;
    if((double)now.QuadPart-desktopNextFrame>desktopFrameTicks*3)desktopNextFrame=(double)now.QuadPart+desktopFrameTicks;
}
void RenderDevice::Release(bool32){if(desktopTimerPeriod){timeEndPeriod(1);desktopTimerPeriod=false;}}

extern "C" __declspec(dllexport) void Desktop_BossPaletteScope(int begin){static uint16 saved[PALETTE_BANK_COUNT][256];if(begin)memcpy(saved,fullPalette,sizeof(saved));else memcpy(fullPalette,saved,sizeof(saved));}

static bool desktopLogicBusy;
extern "C" void Desktop_LogicBusy(int busy){desktopLogicBusy=busy!=0;}
extern "C" __declspec(dllexport) int Desktop_EngineModalFrame(){
 if(desktopLogicBusy||!RenderDevice::isRunning||sceneInfo.state!=ENGINESTATE_REGULAR)return 0;
 static ULONGLONG next;ULONGLONG now=GetTickCount64();if(now<next)return 0;next=now+16;
 AudioDevice::FrameInit();ProcessInputDevices();ProcessEngine();RenderDevice::CopyFrameBuffer();return 1;
}

// HCZ uses palette bank 1 below its waterline. Apply that same authored bank
// only while drawing a desktop Dive arena sprite; never alter another act.
static uint16 desktopDiveWater[256],desktopDiveRows,desktopDiveSaved[256];
static uint8 desktopDiveLines[SCREEN_YSIZE];static bool desktopDiveLoaded;
extern "C" __declspec(dllexport) int Desktop_DivePalette(int begin,int line){
 if(!begin){memcpy(fullPalette[1],desktopDiveSaved,sizeof(desktopDiveSaved));memcpy(gfxLineBuffer,desktopDiveLines,sizeof(desktopDiveLines));return desktopDiveRows;}
 if(!desktopDiveLoaded){desktopDiveLoaded=true;FileInfo f;InitFileInfo(&f);if(LoadFile(&f,"Data/Stages/HCZ/StageConfig.bin",FMODE_RB)){if(ReadInt32(&f,false)==RSDK_SIGNATURE_CFG){ReadInt8(&f);int count=ReadInt8(&f);char name[256];for(int n=0;n<count;n++)ReadString(&f,name);for(int bank=0;bank<8;bank++){uint16 rows=ReadInt16(&f);if(bank==1)desktopDiveRows=rows;for(int row=0;row<16;row++)if(rows&(1<<row))for(int c=0;c<16;c++){int r=ReadInt8(&f),g=ReadInt8(&f),b=ReadInt8(&f);if(bank==1)desktopDiveWater[row*16+c]=RGB888_TO_RGB565(r,g,b);}}}CloseFile(&f);}}
 memcpy(desktopDiveSaved,fullPalette[1],sizeof(desktopDiveSaved));memcpy(desktopDiveLines,gfxLineBuffer,sizeof(desktopDiveLines));memcpy(fullPalette[1],fullPalette[0],sizeof(desktopDiveSaved));for(int row=0;row<16;row++)if(desktopDiveRows&(1<<row))memcpy(fullPalette[1]+row*16,desktopDiveWater+row*16,32);SetActivePalette(0,0,SCREEN_YSIZE);SetActivePalette(1,CLAMP(line,0,SCREEN_YSIZE),SCREEN_YSIZE);return desktopDiveRows;
}

extern "C" __declspec(dllexport) int Desktop_TestDivePalette(){
 uint16 palette[PALETTE_BANK_COUNT][256];uint8 lines[SCREEN_YSIZE];memcpy(palette,fullPalette,sizeof(palette));memcpy(lines,gfxLineBuffer,sizeof(lines));int result=Desktop_DivePalette(1,100)?1:0;if(gfxLineBuffer[99]==0&&gfxLineBuffer[100]==1)result|=2;Desktop_DivePalette(0,0);if(!memcmp(palette,fullPalette,sizeof(palette))&&!memcmp(lines,gfxLineBuffer,sizeof(lines)))result|=4;return result;
}
