static void desktopControllerTransform(EntityPlayer*p,RSDKControllerState*c){
 if(!c->keyY.press||menuOpen||lifecycleMode||gameplayPaused||boss.kind==21||boss.kind==22||!combatAlive(p)||!Desktop_SuperAllowed())return;
 Entity*saved=SceneInfo->entity;uint16 slot=SceneInfo->entitySlot;
 SceneInfo->entity=(Entity*)p;SceneInfo->entitySlot=RSDK.GetEntitySlot(p);
 Desktop_BeginPlayerPalette(p);Player_TryTransform(p,0x7F);Desktop_EndPlayerPalette(p);
 SceneInfo->entity=saved;SceneInfo->entitySlot=slot;
}
static void opponentQueueRespawn(EntityPlayer*p){
 int n=opponentIndexFor(p);if(n<0||opponents[n].waitingRespawn)return;
 opponents[n].waitingRespawn=1;opponents[n].respawnAge=0;opponents[n].dying=0;
 p->deathType=0;p->rings=0;p->superState=SUPERSTATE_NONE;p->superBlendState=p->superBlendAmount=0;p->isTransforming=false;p->interaction=false;p->onGround=false;
 p->state=Player_State_Static;p->nextAirState=p->nextGroundState=StateMachine_None;
 p->velocity=(Vector2){0,-fixed(6)};p->groundVel=0;p->blinkTimer=p->invincibleTimer=0;p->visible=true;
 Player_ChangeCharacter(p,p->characterID);RSDK.SetSpriteAnimation(p->aniFrames,ANI_DIE,&p->animator,true,0);RSDK.PlaySfx(Player->sfxHurt,false,255);
 logLine("MULTIPLAYER controlled opponent down; waiting for encounter end");
}
static int opponentWaitingBefore(EntityPlayer*p){
 int n=opponentIndexFor(p);if(n<0||!opponents[n].waitingRespawn)return 0;
 p->state=Player_State_Static;p->interaction=false;p->deathType=0;
 if(++opponents[n].respawnAge<90){p->position.y+=p->velocity.y;p->velocity.y+=0x3800;p->visible=p->position.y<fixed(worldH+64);}else p->visible=false;
 return 1;
}
static void opponentRespawnTick(void){
 if(boss.kind||rivalWaiting||respawnTimer||gameOver||lifecycleMode)return;
 int sides=0,playerTeam=combatAlive(player());EntityPlayer*anchor=playerTeam?player():NULL;
 if(buddyCharacter&&combatAlive(RSDK_GET_ENTITY(SLOT_PLAYER2,Player))){playerTeam=1;if(!anchor)anchor=RSDK_GET_ENTITY(SLOT_PLAYER2,Player);}
 for(int n=0;n<DESKTOP_OPPONENT_CAPACITY;n++)if(opponents[n].active){EntityPlayer*p=RSDK_GET_ENTITY(opponentSlots[n],Player);if(!combatAlive(p))continue;if(!anchor)anchor=p;if(opponentTeammate(p))playerTeam=1;else sides++;}
 sides+=playerTeam;if(sides>1||!anchor)return;
 for(int n=0;n<DESKTOP_OPPONENT_CAPACITY;n++)if(opponents[n].active&&opponents[n].waitingRespawn&&opponents[n].respawnAge>=90){
  EntityPlayer*p=RSDK_GET_ENTITY(opponentSlots[n],Player);if(!controlledOpponentRespawn){removeOneOpponent(p);continue;}
  opponents[n].waitingRespawn=opponents[n].respawnAge=opponents[n].dying=0;
  coopRestore(p,anchor);p->lives=1;p->stateInput=Desktop_OpponentManualInput;
  logLine("MULTIPLAYER controlled opponent returned after battle");
 }
}

static void opponentFinishEncounter(void){
 if(!controlledOpponentRespawn||bossRush)return;EntityPlayer*anchor=combatAlive(player())?player():NULL;
 for(int slot=1;slot<DESKTOP_PARTY_COUNT&&!anchor;slot++){EntityPlayer*p=RSDK_GET_ENTITY(slot,Player);if(combatAlive(p))anchor=p;}if(!anchor)return;
 for(int n=0;n<DESKTOP_OPPONENT_CAPACITY;n++)if(opponents[n].active&&opponents[n].waitingRespawn){EntityPlayer*p=RSDK_GET_ENTITY(opponentSlots[n],Player);opponents[n].waitingRespawn=opponents[n].respawnAge=opponents[n].dying=0;coopDead[opponentSlots[n]]=0;coopRestore(p,anchor);p->stateInput=Desktop_OpponentManualInput;p->lives=1;}
}
