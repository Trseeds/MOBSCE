#include "MOBSCE.h"
#include "GAME.h"

// // //TESTING!!!
// // //============================================================================================================================================================================================

// // void PrintObject(Object* Object, char* Buffer)
// // {
// //     snprintf(Buffer,STRING_BUFFER_SIZE,"\n\tIsUsed: %d\n\tID: %lld\n\tReferenceIndex: %d\n\tName: \"%s\"",Object->IsUsed,Object->ID,Object->ReferenceIndex,Object->Name);   
// // }

// // void PrintActor(Actor* Actor, char* Buffer)
// // {
// //     snprintf(Buffer,STRING_BUFFER_SIZE,"%s\n\tPosition:\n\t\tX: %f\n\t\tY: %f\n\tDimesions:\n\t\tX: %d\n\t\tY: %d\n\tVoice: %d\n\tRoutine: 0x%p\n\tCustomData: 0x%p",Buffer,Actor->Position.X,Actor->Position.Y,Actor->Dimensions.X,Actor->Dimensions.Y,Actor->Voice,Actor->Routine,Actor->CustomData);
// // }

// // void PrintActorPool(Object* Objects, uint32 num)
// // {
// //     for(int i = 0; i < num; i++)
// //     {
// //         char Buffer[STRING_BUFFER_SIZE];
// //         PrintObject((Object*)(((bytepointer)(Objects))+i*sizeof(struct Actor)),Buffer);
// //         PrintActor((Actor*)(((bytepointer)(Objects))+i*sizeof(struct Actor)),Buffer);
// //         puts(Buffer);
// //     }
// // }

// // //============================================================================================================================================================================================

// // /*
// // Edit this function to free the appropriate user allocated resources. 
// // Called blindly by the engine. Do NOT Free the actors themselves, this will
// // result in a crash.
// // */

void ActorFreeFunction(void* ActorPtr)
{
    Actor* FActor = (Actor*)ActorPtr;
    if(FActor->IsUsed && FActor->CustomData)
    {
        free(FActor->CustomData);
    }
}



// // void AlignSpriteToActor(Sprite* Sprite, Engine* Engine)
// // {
// //     SpriteRenderParameters* SRP = &Sprite->RenderParameters;
// //     CSD* CD = Sprite->CustomData;
// //     Actor* Actor = Engine->ActorReferences[CD->ActorReference];
// //     if(Actor)
// //     {
// //         if(Actor->ID == CD->ActorID)
// //         {
// //             SRP->Position.X = Actor->Position.X;
// //             SRP->Position.Y = Actor->Position.Y;
// //         }
// //     }
// // }

// // void ActorScreenWrap(uint32 ActorRef, Engine* Engine)
// // {
// //     Actor* Actor = Engine->ActorReferences[ActorRef];
// //     FVector2* AP = &Actor->Position;
// //     Vector2* LD = &Engine->Video.LogicalDimensions;
// //     if(AP->X < 0)
// //     {
// //         AP->X = LD->X;
// //     }
// //     if(AP->X > LD->X)
// //     {
// //         AP->X = 0;
// //     }
// //     if(AP->Y < 0)
// //     {
// //         AP->Y = LD->Y;
// //     }
// //     if(AP->Y > LD->Y)
// //     {
// //         AP->Y = 0;
// //     }
// // }

// // void ApplyPhysics(uint32 ActorRef, Engine* Engine)
// // {
// //     Actor* A = Engine->ActorReferences[ActorRef];
// //     CADGeneric* CD = A->CustomData;
// //     CD->Physics.Velocity.X *= CD->Physics.Drag;
// //     CD->Physics.Velocity.Y *= CD->Physics.Drag;
// //     A->Position.X += CD->Physics.Velocity.X;
// //     A->Position.Y += CD->Physics.Velocity.Y;
// // }

// // void GodRoutine(Actor* God, Engine* Engine)
// // {
// //     CADGOD* CD = (CADGOD*)God->CustomData;
// //     uint32 GR = God->ReferenceIndex;
// //     CD->ResetScene = false;

// //     if(Engine->Input.KeysUp[K_1])
// //     {
// //         ResetScene(Engine);
// //         free(CD->CurrentScene);
// //         Scene* S = calloc(1,sizeof(struct Scene));
// //         CD->CurrentScene = S;
// //         S->SceneNumber = 0;
// //         CD->ResetScene = true;
// //         CreateScene(S,Engine);
// //         PlayMusic(Engine->MusicReferences[S->Musics[MUS_TRACK01]]->Music,-1,Engine);
// //     }
// //     if(Engine->Input.KeysUp[K_2])
// //     {
// //         ResetScene(Engine);
// //         free(CD->CurrentScene);
// //         Scene* S = calloc(1,sizeof(struct Scene));
// //         CD->CurrentScene = S;
// //         S->SceneNumber = 1;
// //         CD->ResetScene = true;
// //         CreateScene(S,Engine);
// //         PlayMusic(Engine->MusicReferences[S->Musics[MUS_TRACK01]]->Music,-1,Engine);
// //     }

// //     if((Engine->Input.KeysDown[K_RIGHTCONTROL] || Engine->Input.KeysDown[K_LEFTCONTROL]) && Engine->Input.KeysDown[K_S])
// //     {
// //         for(int i = 0; i < MIN_ALLOCATE; i++)
// //         {
// //             CreateMonsterGame(GR,Engine);
// //         }
// //     }
// //     if(Engine->Input.KeysDown[K_S])
// //     {
// //         CreateMonsterGame(GR,Engine);
// //     }
// //     if(Engine->Input.KeysDown[K_K])
// //     {
// //         KillMonsterGame(GR,Engine);
// //     }

// // }

// // void BackgroundRoutine(Actor* Background, Engine* Engine)
// // {
// //     CADGeneric* CD = Background->CustomData;
// //     Actor* God = NULL;
// //     CADGOD* GodCD = NULL;
// //     Sprite* S = NULL;
// //     if(CD->Header.SpriteReference != SENTINEL_HANDLE)
// //     {
// //         if(Engine->SpriteReferences[CD->Header.SpriteReference])
// //         {
// //             if(Engine->SpriteReferences[CD->Header.SpriteReference]->ID == CD->Header.SpriteID)
// //             {
// //                 S = Engine->SpriteReferences[CD->Header.SpriteReference];
// //             }
// //         }
// //     }

// //     if(CD->GodReference != SENTINEL_HANDLE)
// //     {
// //         if(Engine->ActorReferences[CD->GodReference]->ID == CD->GodID)
// //         {
// //             God = Engine->ActorReferences[CD->GodReference];
// //             GodCD = God->CustomData;
// //         }
// //     }
// //     if(God)
// //     {
// //         if(GodCD->ResetScene)
// //         {
// //             S->TextureReference = GodCD->CurrentScene->Textures[TXTR_BG];
// //             S->TextureID = Engine->TextureReferences[GodCD->CurrentScene->Textures[TXTR_BG]]->ID;
// //             if(S->TextureReference != SENTINEL_HANDLE)
// //             {
// //                 S->RenderParameters.Texture = Engine->TextureReferences[S->TextureReference]->Texture;
// //             }
// //         }
// //     }
// // }

// // void PlayerRoutine(Actor* Player, Engine* Engine)
// // {
// //     CADPlayer* CD = Player->CustomData;
// //     Input* I = &Engine->Input;
// //     bool* KD = I->KeysDown;
// //     int PN = CD->PlayerNumber;
// //     Actor* God = NULL;
// //     CADGOD* GodCD = NULL;
// //     Sprite* S = NULL;
// //     if(CD->Header.SpriteReference != SENTINEL_HANDLE)
// //     {
// //         if(Engine->SpriteReferences[CD->Header.SpriteReference])
// //         {
// //             if(Engine->SpriteReferences[CD->Header.SpriteReference]->ID == CD->Header.SpriteID)
// //             {
// //                 S = Engine->SpriteReferences[CD->Header.SpriteReference];
// //             }
// //         }
// //     }

// //     if(CD->GodReference != SENTINEL_HANDLE)
// //     {
// //         if(Engine->ActorReferences[CD->GodReference]->ID == CD->GodID)
// //         {
// //             God = Engine->ActorReferences[CD->GodReference];
// //             GodCD = God->CustomData;
// //         }
// //     }
// //     if(God)
// //     {
// //         if(GodCD->ResetScene)
// //         {
// //             S->TextureReference = GodCD->CurrentScene->Textures[TXTR_PLAYER];
// //             S->TextureID = Engine->TextureReferences[GodCD->CurrentScene->Textures[TXTR_PLAYER]]->ID;
// //             if(S->TextureReference != SENTINEL_HANDLE)
// //             {
// //                 S->RenderParameters.Texture = Engine->TextureReferences[S->TextureReference]->Texture;
// //             }
// //         }
// //     }
    
// //     if(KD[PlayerKeybinds[PN][PB_UP]])
// //     {
// //         CD->Physics.Velocity.Y -= CD->Physics.MoveSpeed;
// //     }
// //     if(KD[PlayerKeybinds[PN][PB_DOWN]])
// //     {
// //         CD->Physics.Velocity.Y += CD->Physics.MoveSpeed;
// //     }
// //     if(KD[PlayerKeybinds[PN][PB_LEFT]])
// //     {
// //         CD->Physics.Velocity.X -= CD->Physics.MoveSpeed;
// //     }
// //     if(KD[PlayerKeybinds[PN][PB_RIGHT]])
// //     {
// //         CD->Physics.Velocity.X += CD->Physics.MoveSpeed;
// //     }

// //     ActorScreenWrap(Player->ReferenceIndex,Engine);
// //     ApplyPhysics(Player->ReferenceIndex,Engine);
// // }

// // void MonsterRoutine(Actor* Monster, Engine* Engine)
// // {
// //     Actor* God = NULL;
// //     CADGOD* GodCD = NULL;
// //     Sprite* S = NULL;
// //     CADMonster* CD = Monster->CustomData;
// //     Actor* Target = NULL;

// //     ActorScreenWrap(Monster->ReferenceIndex,Engine);
// //     ApplyPhysics(Monster->ReferenceIndex,Engine);

// //     if(CD->Header.SpriteReference != SENTINEL_HANDLE)
// //     {
// //         if(Engine->SpriteReferences[CD->Header.SpriteReference])
// //         {
// //             if(Engine->SpriteReferences[CD->Header.SpriteReference]->ID == CD->Header.SpriteID)
// //             {
// //                 S = Engine->SpriteReferences[CD->Header.SpriteReference];
// //             }
// //         }
// //     }

// //     if(CD->GodReference != SENTINEL_HANDLE)
// //     {
// //         if(Engine->ActorReferences[CD->GodReference]->ID == CD->GodID)
// //         {
// //             God = Engine->ActorReferences[CD->GodReference];
// //             GodCD = God->CustomData;
// //         }
// //     }
// //     if(God)
// //     {
// //         if(GodCD->ResetScene)
// //         {
// //             S->TextureReference = GodCD->CurrentScene->Textures[TXTR_MONSTER];
// //             S->TextureID = Engine->TextureReferences[GodCD->CurrentScene->Textures[TXTR_MONSTER]]->ID;
// //             if(S->TextureReference != SENTINEL_HANDLE)
// //             {
// //                 S->RenderParameters.Texture = Engine->TextureReferences[S->TextureReference]->Texture;
// //             }
// //         }
// //     }

// //     if(!(Engine->Clock.TotalTicks % 5))
// //     {   
// //         if(CD->TargetReferenceIndex != SENTINEL_HANDLE)
// //         {
// //             Target = Engine->ActorReferences[CD->TargetReferenceIndex];
// //         }

// //         if(Target)
// //         {
// //             if(Target->ID == CD->TargetID)
// //             {
// //                 *(&CD->TargetPosition) = (FVector2){Target->Position.X,Target->Position.Y};
// //             }
// //         }
// //         else
// //         {
// //             if(!(Engine->Clock.TotalTicks % 60))
// //             {
// //                 *(&CD->TargetPosition) = (FVector2){GetRandomNumber(0,Engine->Video.LogicalDimensions.X),GetRandomNumber(0,Engine->Video.LogicalDimensions.Y)};
// //                 uint32 AR = GetActorByName("Player",Engine);
// //                 if(AR != SENTINEL_HANDLE)
// //                 {
// //                     CD->TargetReferenceIndex = AR;
// //                     CD->TargetID = Engine->ActorReferences[AR]->ID;
// //                 }
// //             }
// //         }

// //         if(Monster->Position.X < CD->TargetPosition.X)
// //         {
// //             CD->Physics.Velocity.X += CD->Physics.MoveSpeed;
// //         }
// //         if(Monster->Position.X > CD->TargetPosition.X)
// //         {
// //             CD->Physics.Velocity.X -= CD->Physics.MoveSpeed;
// //         }
// //         if(Monster->Position.Y < CD->TargetPosition.Y)
// //         {
// //             CD->Physics.Velocity.Y += CD->Physics.MoveSpeed;
// //         }
// //         if(Monster->Position.Y > CD->TargetPosition.Y)
// //         {
// //             CD->Physics.Velocity.Y -= CD->Physics.MoveSpeed;
// //         }
// //     }
// // }



// // uint32 CreateGodObject(Engine* Engine)
// // {
// //     Vector2 AP = {0,0};
// //     Vector2 AD = {0,0};
// //     int AV = 0;
// //     CADGOD* CAD = calloc(1,sizeof(struct CADGOD));
// //     *CAD = (CADGOD)
// //     {
// //         (CADHeader){CAD_GOD,ACT_GOD},
// //         NULL,
// //         false
// //     };
// //     return(CreateActor("God Object",AP,AD,AV,CAD,&GodRoutine,Engine));
// // }

// // void CreateBGGame(uint32 GodRef, Engine* Engine)
// // {
// //     Vector3 SP = {0,0,0};
// //     Vector4 SO = {0,0,640,480};
// //     Vector2 SD = {640,480};
// //     void* CSD = NULL;
// //     uint32 ST = ((CADGOD*)(Engine->ActorReferences[GodRef]->CustomData))->CurrentScene->Textures[TXTR_BG];
// //     uint32 SR = CreateSprite("BackGround",SP,SO,SD,ST,CSD,NULL,NULL,Engine);

// //     Vector2 AP = {0,0};
// //     Vector2 AD = {Engine->Video.LogicalDimensions.X,Engine->Video.LogicalDimensions.Y};
// //     int AV = 0;
// //     CADGeneric* CAD = calloc(1,sizeof(struct CADGeneric));
// //     *CAD = (CADGeneric)
// //     {
// //         (CADHeader){CAD_GENERIC,ACT_BG},
// //         (CADPhysics){(FVector2){0.00,0.00},0.50,0.99,0.75},
// //         GodRef,
// //         Engine->ActorReferences[GodRef]->ID
// //     };
// //     uint32 AR = CreateActor("Background",AP,AD,AV,CAD,&BackgroundRoutine,Engine);
// //     Actor* A;
// //     if(AR != SENTINEL_HANDLE)
// //     {
// //         A = Engine->ActorReferences[AR];
// //     }
// //     else
// //     {
// //         return;
// //     }

// //     CAD->Header.SpriteID = Engine->SpriteReferences[SR]->ID;
// //     CAD->Header.SpriteReference = SR;
// // }

// // void CreatePlayerGame(uint8 PlayerNumber, uint32 GodRef, Engine* Engine)
// // {
// //     Vector2 AP = {GetRandomNumber(0,Engine->Video.LogicalDimensions.X),GetRandomNumber(0,Engine->Video.LogicalDimensions.Y)};
// //     Vector2 AD = {16,16};
// //     int AV = 0;
// //     CADPlayer* CAD = calloc(1,sizeof(struct CADPlayer));
// //     *CAD = (CADPlayer)
// //     {
// //         (CADHeader){CAD_PLAYER,ACT_PLAYER},
// //         (CADPhysics){(FVector2){0.00,0.00},0.50,0.99,0.75},
// //         GodRef,
// //         Engine->ActorReferences[GodRef]->ID,
// //         PlayerNumber
// //     };
// //     uint32 AR = CreateActor("Player",AP,AD,AV,CAD,&PlayerRoutine,Engine);
// //     Actor* A;
// //     if(AR != SENTINEL_HANDLE)
// //     {
// //         A = Engine->ActorReferences[AR];
// //     }
// //     else
// //     {
// //         return;
// //     }

// //     Vector3 SP = {AP.X,AP.Y,1000};
// //     Vector4 SO = {0,0,16,16};
// //     Vector2 SD = {16,16};
// //     CSD* CSDD = calloc(1,sizeof(struct CSD));
// //     *CSDD = (CSD){A->ReferenceIndex,A->ID};
// //     uint32 ST = ((CADGOD*)(Engine->ActorReferences[GodRef]->CustomData))->CurrentScene->Textures[TXTR_PLAYER];
// //     uint32 SR = CreateSprite("Player",SP,SO,SD,ST,CSDD,A,AlignSpriteToActor,Engine);

// //     CAD->Header.SpriteID = Engine->SpriteReferences[SR]->ID;
// //     CAD->Header.SpriteReference = SR;
// // }

// // void CreateMonsterGame(uint32 GodRef, Engine* Engine)
// // {
// //     Vector2 AP = {GetRandomNumber(0,Engine->Video.LogicalDimensions.X),GetRandomNumber(0,Engine->Video.LogicalDimensions.Y)};
// //     Vector2 AD = {32,32};
// //     int AV = 0;
// //     CADMonster* CAD = calloc(1,sizeof(struct CADMonster));
// //     *CAD = (CADMonster)
// //     {
// //         (CADHeader){CAD_MONSTER,ACT_MONSTER},
// //         (CADPhysics){(FVector2){0.00,0.00},1.50,0.99,0.75},
// //         GodRef,
// //         Engine->ActorReferences[GodRef]->ID,
// //         SENTINEL_HANDLE,
// //         0,
// //         (FVector2){0.00,0.00}
// //     };
// //     uint32 AR = CreateActor("Monster",AP,AD,AV,CAD,&MonsterRoutine,Engine);
// //     Actor* A;
// //     if(AR != SENTINEL_HANDLE)
// //     {
// //         A = Engine->ActorReferences[AR];
// //     }
// //     else
// //     {
// //         return;
// //     }

// //     Vector3 SP = {AP.X,AP.Y,1};
// //     Vector4 SO = {0,0,32,32};
// //     Vector2 SD = {32,32};
// //     CSD* CSDD = calloc(1,sizeof(struct CSD));
// //     *CSDD = (CSD){A->ReferenceIndex,A->ID};
// //     uint32 ST = ((CADGOD*)(Engine->ActorReferences[GodRef]->CustomData))->CurrentScene->Textures[TXTR_MONSTER];
// //     uint32 SR = CreateSprite("Monster",SP,SO,SD,ST,CSDD,A,AlignSpriteToActor,Engine);
// //     if(SR != SENTINEL_HANDLE)
// //     {
// //         Sprite* S = Engine->SpriteReferences[SR];
// //         S->RenderParameters.Tint = (Vector3){GetRandomNumber(0,255),GetRandomNumber(0,255),GetRandomNumber(0,255)};
// //     }

// //     CAD->Header.SpriteID = Engine->SpriteReferences[SR]->ID;
// //     CAD->Header.SpriteReference = SR;
// // }

// // void KillMonsterGame(uint32 GodRef, Engine* Engine)
// // {
// //     uint32 AR = GetActorByName("Monster",Engine);
// //     if(AR != SENTINEL_HANDLE)
// //     {
// //         Actor* A = Engine->ActorReferences[AR];
// //         Sprite* S = Engine->SpriteReferences[(((CADMonster*)(A->CustomData))->Header.SpriteReference)];
// //         if(S->ID == (((CADMonster*)(A->CustomData))->Header.SpriteID))
// //         {
// //             DestroySprite(S,Engine);
// //             PlaySound(Engine->SoundReferences[((CADGOD*)(Engine->ActorReferences[((CADMonster*)(A->CustomData))->GodReference]->CustomData))->CurrentScene->Sounds[SND_MONSTER_DIE]]->Sound,A->Voice%Engine->Config.Voices,ScreenVolume((int)(A->Position.X),Engine->Video.LogicalDimensions.X/2,Engine),ScreenPan((int)(A->Position.X),Engine->Video.LogicalDimensions.X/2,Engine),Engine); //the worst function call ever written?
// //             DestroyActor(Engine->ActorReferences[AR],Engine);
// //         }
// //     }
// // }

// // Scene* CreateScene(Scene* Scene, Engine* Engine)
// // {
// //     char Buffer[STRING_BUFFER_SIZE];
// //     if(Scene->SceneNumber == 0)
// //     {
// //         Scene->Textures[TXTR_BG] = CreateTexture(GetAssetPath("Assets/Images/Backgrounds/SuperEvilBG.png",Buffer,Engine),"BG",Engine);
// //         Scene->Textures[TXTR_PLAYER] = CreateTexture(GetAssetPath("Assets/Images/Sprites/Player.png",Buffer,Engine),"Player",Engine);
// //         Scene->Textures[TXTR_MONSTER] = CreateTexture(GetAssetPath("Assets/Images/Sprites/Monster.png",Buffer,Engine),"Monster",Engine);
// //         Scene->Musics[MUS_TRACK01] = CreateMusic(GetAssetPath("Assets/Sounds/Music/Waiting for Romero to Play.mp3",Buffer,Engine),"WFRTP",Engine);
// //         Scene->Sounds[SND_MONSTER_DIE] = CreateSound(GetAssetPath("Assets/Sounds/Cough.wav",Buffer,Engine),"Cough",Engine);
// //         PlayMusic(Engine->MusicReferences[Scene->Musics[MUS_TRACK01]]->Music,-1,Engine);
// //     }
// //     if(Scene->SceneNumber == 1)
// //     {
// //         Scene->Textures[TXTR_BG] = CreateTexture(GetAssetPath("Assets/Images/Backgrounds/TestBG.png",Buffer,Engine),"BG",Engine);
// //         Scene->Textures[TXTR_PLAYER] = CreateTexture(GetAssetPath("Assets/Images/Sprites/Monster.png",Buffer,Engine),"Player",Engine);
// //         Scene->Textures[TXTR_MONSTER] = CreateTexture(GetAssetPath("Assets/Images/Sprites/Player.png",Buffer,Engine),"Monster",Engine);
// //         Scene->Musics[MUS_TRACK01] = CreateMusic(GetAssetPath("Assets/Sounds/Music/Waiting for Romero to Play.mp3",Buffer,Engine),"WFRTP",Engine);
// //         Scene->Sounds[SND_MONSTER_DIE] = CreateSound(GetAssetPath("Assets/Sounds/Cough.wav",Buffer,Engine),"Cough",Engine);
// //     }
// //     return(Scene);
// // }

// // void ResetScene(Engine* Engine)
// // {
// //     for(int i = 0; i < Engine->Resource.AllocatedTextureMemory; i++)
// //     {
// //         if(Engine->Textures->IsUsed)
// //         {
// //             DestroyTexture(&Engine->Textures[i],Engine);
// //         }
// //     }
// //     for(int i = 0; i < Engine->Resource.AllocatedSoundMemory; i++)
// //     {
// //         if(Engine->Sounds->IsUsed)
// //         {
// //             DestroySound(&Engine->Sounds[i],Engine);
// //         }
// //     }
// //     for(int i = 0; i < Engine->Resource.AllocatedMusicMemory; i++)
// //     {
// //         if(Engine->Musics->IsUsed)
// //         {
// //             DestroyMusic(&Engine->Musics[i],Engine);
// //         }
// //     }
// // }

// // uint32 InitGame(Engine* Engine)
// // {
// //     Actor* GO = Engine->ActorReferences[CreateGodObject(Engine)];
// //     uint32 GRF = GO->ReferenceIndex;
// //     Scene* S = calloc(1,sizeof(struct Scene));
// //     CreateScene(S,Engine);
// //     ((CADGOD*)(GO->CustomData))->CurrentScene = S;
// //     CreateBGGame(GRF,Engine);
// //     CreatePlayerGame(1,GRF,Engine);
// //     return(GRF);
// // }



// // int main(int argc, char* argv[])
// // {
// //     Engine* Engine = InitEngine("Config.ini","MOBSCE Demo","Assets/Images/Icon.png",ERROR_SHOW_ALL,WARNING_SHOW_ALL,100,true,true,NULL);
// //     uint32 GodRef = InitGame(Engine);

// //     while(Engine->Running)
// //     {
// //         for(int i = 0; i < EVENT_QUEUE_SIZE; i++)
// //         {
// //             if(Engine->Events[i].type == SDL_QUIT)
// //             {
// //                 CleanupEngine(Engine);
// //                 OSMemoryFree(Engine,sizeof(struct Engine));
// //                 return(0);
// //             }
// //         }

// //         if(Engine->Input.KeysUp[GM_QUIT])
// //         {
// //             ResetScene(Engine);
// //             CleanupEngine(Engine);
// //             OSMemoryFree(Engine,sizeof(struct Engine));
// //             return(0);
// //         }
// //         if(Engine->Input.KeysUp[GM_RESTART])
// //         {
// //             ResetScene(Engine);
// //             CleanupEngine(Engine);
// //             OSMemoryFree(Engine,sizeof(struct Engine));
// //             Engine = InitEngine("Config.ini","MOBSCE Demo","Assets/Images/Icon.png",ERROR_SHOW_ALL,WARNING_SHOW_ALL,100,true,true,NULL);
// //             InitGame(Engine);
// //         }
// //         if(Engine->Input.KeysUp[K_T]) //trigger testing stuffs
// //         {
// //             //PrintActorPool((Object*)Engine->Actors,Engine->Resource.AllocatedActorMemory);
// //             ResourceInfo R;
// //             InitPool(R,Engine);
// //         }
// //         if(Engine->Clock.TotalTicks && (int)(Engine->Clock.FrameRate))
// //         {
// //             if(!(Engine->Clock.TotalTicks % (int)(Engine->Clock.FrameRate)))
// //             {
// //                 printf("\r%f",(Engine->Clock.FrameRate));
// //                 // printf("\r%d",Engine->Resource.NumberOfActors+Engine->Resource.NumberOfSprites);
// //             }
// //         }

// //         RunEngine(Engine);
// //     }
// // }

// void ApplyPhysics(Actor* Actor)
// {
//     CADTest* CD = (CADTest*)Actor->CustomData;
//     Actor->Position.X += CD->Physics.Velocity.X;
//     Actor->Position.Y += CD->Physics.Velocity.Y;
//     CD->Physics.Velocity.X *= CD->Physics.Drag;
//     CD->Physics.Velocity.Y *= CD->Physics.Drag;
// }

// void PlayerRoutine(Actor* Actor, Engine* Engine)
// {
//     CADTest* CD = (CADTest*)Actor->CustomData;
//     if(Engine->Input.KeysDown[K_UP])
//     {
//         CD->Physics.Velocity.Y -= CD->Physics.MoveSpeed;
//     }
//     if(Engine->Input.KeysDown[K_DOWN])
//     {
//         CD->Physics.Velocity.Y += CD->Physics.MoveSpeed;
//     }
//     if(Engine->Input.KeysDown[K_LEFT])
//     {
//         CD->Physics.Velocity.X -= CD->Physics.MoveSpeed;
//     }
//     if(Engine->Input.KeysDown[K_RIGHT])
//     {
//         CD->Physics.Velocity.X += CD->Physics.MoveSpeed;
//     }

//     if(Actor->Position.X < 0)
//     {
//         Actor->Position.X += 1280;
//     }
//     if(Actor->Position.Y < 0)
//     {
//         Actor->Position.Y += 960;
//     }
//     if(Actor->Position.X > 1280)
//     {
//         Actor->Position.X -= 1280;
//     }
//     if(Actor->Position.Y > 960)
//     {
//         Actor->Position.Y -= 960;
//     }

//     ApplyPhysics(Actor);

//     Sprite* UL = GetSprite(CD->UL,GetMWindow(CD->WUL,Engine),Engine);
//     Sprite* UR = GetSprite(CD->UR,GetMWindow(CD->WUR,Engine),Engine);
//     Sprite* LL = GetSprite(CD->LL,GetMWindow(CD->WLL,Engine),Engine);
//     Sprite* LR = GetSprite(CD->UL,GetMWindow(CD->WLR,Engine),Engine);

//     UL->RenderParameters.Position.X = Actor->Position.X; UL->RenderParameters.Position.Y = Actor->Position.Y;
//     UR->RenderParameters.Position.X = Actor->Position.X-640; UR->RenderParameters.Position.Y = Actor->Position.Y;
//     LL->RenderParameters.Position.X = Actor->Position.X; LL->RenderParameters.Position.Y = Actor->Position.Y-480;
//     LR->RenderParameters.Position.X = Actor->Position.X-640; LR->RenderParameters.Position.Y = Actor->Position.Y-480;
// }

// void MonsterRoutine(Actor* M, Engine* Engine)
// {
//     CADTest* CD = (CADTest*)M->CustomData;
//     M->Position.X += CD->Physics.Velocity.X;
//     M->Position.Y += CD->Physics.Velocity.Y;
//     CD->Physics.Velocity.X *= CD->Physics.Drag;
//     CD->Physics.Velocity.Y *= CD->Physics.Drag;
//     if(!(Engine->Clock.TotalTicks % 5))
//     {
//         Actor* T = GetActor(GetActorByName("Player",Engine),Engine);

//         if(M->Position.Y > T->Position.Y)
//         {
//             CD->Physics.Velocity.Y -= CD->Physics.MoveSpeed;
//         }
//         if(M->Position.Y < T->Position.Y)
//         {
//             CD->Physics.Velocity.Y += CD->Physics.MoveSpeed;
//         }
//         if(M->Position.X > T->Position.X)
//         {
//             CD->Physics.Velocity.X -= CD->Physics.MoveSpeed;
//         }
//         if(M->Position.X < T->Position.X)
//         {
//             CD->Physics.Velocity.X += CD->Physics.MoveSpeed;
//         }
//     }
//     if(M->Position.X < 0)
//     {
//         M->Position.X += 1280;
//     }
//     if(M->Position.Y < 0)
//     {
//         M->Position.Y += 960;
//     }
//     if(M->Position.X > 1280)
//     {
//         M->Position.X -= 1280;
//     }
//     if(M->Position.Y > 960)
//     {
//         M->Position.Y -= 960;
//     }

//     ApplyPhysics(M);

//     Sprite* UL = GetSprite(CD->UL,GetMWindow(CD->WUL,Engine),Engine);
//     Sprite* UR = GetSprite(CD->UR,GetMWindow(CD->WUR,Engine),Engine);
//     Sprite* LL = GetSprite(CD->LL,GetMWindow(CD->WLL,Engine),Engine);
//     Sprite* LR = GetSprite(CD->UL,GetMWindow(CD->WLR,Engine),Engine);

//     UL->RenderParameters.Position.X = M->Position.X; UL->RenderParameters.Position.Y = M->Position.Y;
//     UR->RenderParameters.Position.X = M->Position.X-640; UR->RenderParameters.Position.Y = M->Position.Y;
//     LL->RenderParameters.Position.X = M->Position.X; LL->RenderParameters.Position.Y = M->Position.Y-480;
//     LR->RenderParameters.Position.X = M->Position.X-640; LR->RenderParameters.Position.Y = M->Position.Y-480;
// }

// Window* CreateTestWindow(char* Name, int x, int y, int w, int h, Engine* Engine)
// {
//     char Buffer[STRING_BUFFER_SIZE] = "\0";
//     Vector2 D = {w,h};
//     Vector2 P = {x,y};
//     return(GetMWindow(CreateMWindow(Name,GetAssetPath("Assets/Images/Icon.png",Buffer,Engine),D,P,SDL_WINDOW_SHOWN|SDL_WINDOW_BORDERLESS,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC,Engine),Engine));
// }

// Sprite* CreateTestSprite(char* Name, Vector2 Dimensions, Vector4 Origin, Vector2 Position, Window* Window, Texture* Texture, Engine* Engine)
// {
//     Sprite* S = GetSprite(CreateSprite(Name,Window,Engine),Window,Engine);
//     S->TextureReference = Texture->ReferenceIndex;
//     S->TextureID = Texture->ID;
//     S->RenderParameters.Dimensions.X = Dimensions.X; S->RenderParameters.Dimensions.Y = Dimensions.Y;
//     S->RenderParameters.Origin.X = Origin.X; S->RenderParameters.Origin.Y = Origin.Y; S->RenderParameters.Origin.Z = Origin.Z; S->RenderParameters.Origin.W = Origin.W;
//     S->RenderParameters.Position.X = Position.X; S->RenderParameters.Position.Y = Position.Y;
//     return(S);
// }

// void CreateMonster(handle* WH, Engine* Engine)
// {
//     char Buffer[STRING_BUFFER_SIZE];
//     Sprite* UL = GetSprite(CreateSprite("Monster",GetMWindow(WH[0],Engine),Engine),GetMWindow(WH[0],Engine),Engine);
//     Texture* ULT = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Sprites/Monster.png",Buffer,Engine),"Upper Left Monster",GetMWindow(WH[0],Engine),Engine),GetMWindow(WH[0],Engine),Engine);
//     Sprite* UR = GetSprite(CreateSprite("Monster",GetMWindow(WH[1],Engine),Engine),GetMWindow(WH[1],Engine),Engine);
//     Texture* URT = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Sprites/Monster.png",Buffer,Engine),"Upper Right Monster",GetMWindow(WH[1],Engine),Engine),GetMWindow(WH[1],Engine),Engine);
//     Sprite* LL = GetSprite(CreateSprite("Monster",GetMWindow(WH[2],Engine),Engine),GetMWindow(WH[2],Engine),Engine);
//     Texture* LLT = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Sprites/Monster.png",Buffer,Engine),"Lower Left Monster",GetMWindow(WH[2],Engine),Engine),GetMWindow(WH[2],Engine),Engine);
//     Sprite* LR = GetSprite(CreateSprite("Monster",GetMWindow(WH[3],Engine),Engine),GetMWindow(WH[3],Engine),Engine);
//     Texture* LRT = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Sprites/Monster.png",Buffer,Engine),"Lower Right Monster",GetMWindow(WH[3],Engine),Engine),GetMWindow(WH[3],Engine),Engine);
//     CADTest* CD = calloc(1,sizeof(struct CADTest));

//     UL->RenderParameters.Dimensions.X = 32; UL->RenderParameters.Dimensions.Y = 32;
//     UL->RenderParameters.Origin.X = 0; UL->RenderParameters.Origin.Y = 0; UL->RenderParameters.Origin.Z = 32; UL->RenderParameters.Origin.W = 32;
//     UL->RenderParameters.Position.Z = 2;
//     UL->TextureID = ULT->ID;
//     UL->TextureReference = ULT->ReferenceIndex;
//     UL->RenderParameters.Visible = true;

//     UR->RenderParameters.Dimensions.X = 32; UR->RenderParameters.Dimensions.Y = 32;
//     UR->RenderParameters.Origin.X = 0; UR->RenderParameters.Origin.Y = 0; UR->RenderParameters.Origin.Z = 32; UR->RenderParameters.Origin.W = 32;
//     UR->RenderParameters.Position.Z = 2;
//     UR->TextureID = URT->ID;
//     UR->TextureReference = URT->ReferenceIndex;
//     UR->RenderParameters.Visible = true;

//     LL->RenderParameters.Dimensions.X = 32; LL->RenderParameters.Dimensions.Y = 32;
//     LL->RenderParameters.Origin.X = 0; LL->RenderParameters.Origin.Y = 0; LL->RenderParameters.Origin.Z = 32; LL->RenderParameters.Origin.W = 32;
//     LL->RenderParameters.Position.Z = 2;
//     LL->TextureID = LLT->ID;
//     LL->TextureReference = LLT->ReferenceIndex;
//     LL->RenderParameters.Visible = true;

//     LR->RenderParameters.Dimensions.X = 32; LR->RenderParameters.Dimensions.Y = 32;
//     LR->RenderParameters.Origin.X = 0; LR->RenderParameters.Origin.Y = 0; LR->RenderParameters.Origin.Z = 32; LR->RenderParameters.Origin.W = 32;
//     LR->RenderParameters.Position.Z = 2;
//     LR->TextureID = LRT->ID;
//     LR->TextureReference = LRT->ReferenceIndex;
//     LR->RenderParameters.Visible = true;

//     CD->WUL = WH[0];
//     CD->WUR = WH[1];
//     CD->WLL = WH[2];
//     CD->WLR = WH[3];
//     CD->UL = UL->ReferenceIndex;
//     CD->UR = UR->ReferenceIndex;
//     CD->LL = LL->ReferenceIndex;
//     CD->LR = LR->ReferenceIndex;
//     CD->Physics.Drag = 0.99;
//     CD->Physics.Friction = 0.90;
//     CD->Physics.MoveSpeed = GetRandomNumber(1,10)*0.1;
//     CreateActor("Monster",&MonsterRoutine,CD,Engine);
// }

// void InitGame(handle* WH, Engine* Engine)
// {
//     int XS = 640;
//     int YS = 480;
//     char Buffer[STRING_BUFFER_SIZE];
//     Window* W1 = CreateTestWindow("MOBSCE Test | Upper Left",0,0,XS,YS,Engine);
//     Window* W2 = CreateTestWindow("MOBSCE Test | Upper Right",XS,0,XS,YS,Engine);
//     Window* W3 = CreateTestWindow("MOBSCE Test | Lower Left",0,YS,XS,YS,Engine);
//     Window* W4 = CreateTestWindow("MOBSCE Test | Lower Right",XS,YS,XS,YS,Engine);
//     Texture* T1 = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Backgrounds/SuperEvilBG.png",Buffer,Engine),"Background",W1,Engine),W1,Engine);
//     Texture* T2 = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Backgrounds/SuperEvilBG.png",Buffer,Engine),"Background",W2,Engine),W2,Engine);
//     Texture* T3 = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Backgrounds/SuperEvilBG.png",Buffer,Engine),"Background",W3,Engine),W3,Engine);
//     Texture* T4 = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Backgrounds/SuperEvilBG.png",Buffer,Engine),"Background",W4,Engine),W4,Engine);
//     CreateTestSprite("BG Upper Left",(Vector2){XS,YS},(Vector4){0,0,XS,YS},(Vector2){0,0},W1,T1,Engine);
//     CreateTestSprite("BG Upper Right",(Vector2){XS,YS},(Vector4){XS,0,XS*2,YS},(Vector2){0,0},W2,T2,Engine);
//     CreateTestSprite("BG Lower Left",(Vector2){XS,YS},(Vector4){0,YS,XS,YS*2},(Vector2){0,0},W3,T3,Engine);
//     CreateTestSprite("BG Lower Right",(Vector2){XS,YS},(Vector4){XS,YS,XS*2,YS*2},(Vector2){0,0},W4,T4,Engine);

//     CADTest* CAD = calloc(1,sizeof(CADTest));

//     Sprite* UL = GetSprite(CreateSprite("Upper Left Player",W1,Engine),W1,Engine);
//     Texture* ULT = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Sprites/Player.png",Buffer,Engine),"Upper Left Player",W1,Engine),W1,Engine);
//     UL->RenderParameters.Dimensions.X = 16; UL->RenderParameters.Dimensions.Y = 16;
//     UL->RenderParameters.Origin.X = 0; UL->RenderParameters.Origin.Y = 0; UL->RenderParameters.Origin.Z = 16; UL->RenderParameters.Origin.W = 16;
//     UL->RenderParameters.Position.Z = 1;
//     UL->TextureID = ULT->ID;
//     UL->TextureReference = ULT->ReferenceIndex;
//     UL->RenderParameters.Visible = true;

//     Sprite* UR = GetSprite(CreateSprite("Upper Right Player",W2,Engine),W2,Engine);
//     Texture* URT = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Sprites/Player.png",Buffer,Engine),"Upper Right Player",W2,Engine),W2,Engine);
//     UR->RenderParameters.Dimensions.X = 16; UR->RenderParameters.Dimensions.Y = 16;
//     UR->RenderParameters.Origin.X = 0; UR->RenderParameters.Origin.Y = 0; UR->RenderParameters.Origin.Z = 16; UR->RenderParameters.Origin.W = 16;
//     UR->RenderParameters.Position.Z = 1;
//     UR->TextureID = URT->ID;
//     UR->TextureReference = URT->ReferenceIndex;
//     UR->RenderParameters.Visible = true;

//     Sprite* LL = GetSprite(CreateSprite("Lower Left Player",W3,Engine),W3,Engine);
//     Texture* LLT = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Sprites/Player.png",Buffer,Engine),"Lower Left Player",W3,Engine),W3,Engine);
//     LL->RenderParameters.Dimensions.X = 16; LL->RenderParameters.Dimensions.Y = 16;
//     LL->RenderParameters.Origin.X = 0; LL->RenderParameters.Origin.Y = 0; LL->RenderParameters.Origin.Z = 16; LL->RenderParameters.Origin.W = 16;
//     LL->RenderParameters.Position.Z = 1;
//     LL->TextureID = LLT->ID;
//     LL->TextureReference = LLT->ReferenceIndex;
//     LL->RenderParameters.Visible = true;

//     Sprite* LR = GetSprite(CreateSprite("Lower Right Player",W4,Engine),W4,Engine);
//     Texture* LRT = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Sprites/Player.png",Buffer,Engine),"Lower Right Player",W4,Engine),W4,Engine);
//     LR->RenderParameters.Dimensions.X = 16; LR->RenderParameters.Dimensions.Y = 16;
//     LR->RenderParameters.Origin.X = 0; LR->RenderParameters.Origin.Y = 0; LR->RenderParameters.Origin.Z = 16; LR->RenderParameters.Origin.W = 16;
//     LR->RenderParameters.Position.Z = 1;
//     LR->TextureID = LRT->ID;
//     LR->TextureReference = LRT->ReferenceIndex;
//     LR->RenderParameters.Visible = true;

//     CAD->UL = UL->ReferenceIndex;
//     CAD->UR = UR->ReferenceIndex;
//     CAD->LL = LL->ReferenceIndex;
//     CAD->LR = LR->ReferenceIndex;
//     CAD->WUL = W1->ReferenceIndex;
//     CAD->WUR = W2->ReferenceIndex;
//     CAD->WLL = W3->ReferenceIndex;
//     CAD->WLR = W4->ReferenceIndex;
//     CAD->Physics.Drag = 0.99;
//     CAD->Physics.Friction = 0.90;
//     CAD->Physics.MoveSpeed = 0.5;
//     Actor* A = GetActor(CreateActor("Player",&PlayerRoutine,CAD,Engine),Engine);

//     WH[0] = W1->ReferenceIndex;
//     WH[1] = W2->ReferenceIndex;
//     WH[2] = W3->ReferenceIndex;
//     WH[3] = W4->ReferenceIndex;
// }

// int main(int argc, char* argv[])
// {
//     char Buffer[STRING_BUFFER_SIZE] = "\0";
//     Engine* Engine = InitEngine(ERROR_SHOW_ALL,WARNING_SHOW_ALL,true,true);
//     handle WH[4];
//     InitGame(WH,Engine);
    
//     while(Engine->Running)
//     {
        
//         for(int i = 0; i < EVENT_QUEUE_SIZE; i++)
//         {
//             if(Engine->Events[i].window.windowID == GetMWindow(WH[0],Engine)->EventID)
//             {
//                 if(Engine->Events[i].window.event == SDL_WINDOWEVENT_CLOSE)
//                 {
//                     DestroyMWindow(GetMWindow(WH[0],Engine),Engine);
//                 }
//             }
//             if(Engine->Events[i].window.windowID == GetMWindow(WH[1],Engine)->EventID)
//             {
//                 if(Engine->Events[i].window.event == SDL_WINDOWEVENT_CLOSE)
//                 {
//                     DestroyMWindow(GetMWindow(WH[1],Engine),Engine);
//                 }
//             }
//             if(Engine->Events[i].window.windowID == GetMWindow(WH[2],Engine)->EventID)
//             {
//                 if(Engine->Events[i].window.event == SDL_WINDOWEVENT_CLOSE)
//                 {
//                     DestroyMWindow(GetMWindow(WH[2],Engine),Engine);
//                 }
//             }
//             if(Engine->Events[i].window.windowID == GetMWindow(WH[3],Engine)->EventID)
//             {
//                 if(Engine->Events[i].window.event == SDL_WINDOWEVENT_CLOSE)
//                 {
//                     DestroyMWindow(GetMWindow(WH[3],Engine),Engine);
//                 }
//             }
//         }
//         if(Engine->Input.KeysUp[K_ESCAPE])
//         {
//             CleanupEngine(Engine);
//             break;
//         }
//         if(Engine->Input.KeysUp[K_R])
//         {
//             CleanupEngine(Engine);
//             Engine = InitEngine(ERROR_SHOW_ALL,WARNING_SHOW_ALL,true,true);
//             InitGame(WH,Engine);
//         }
//         if(Engine->Input.KeysUp[K_J])
//         {
//             Window* W1 = GetMWindow(WH[0],Engine);
//             Window* W2 = GetMWindow(WH[1],Engine);
//             Window* W3 = GetMWindow(WH[2],Engine);
//             Window* W4 = GetMWindow(WH[3],Engine);
//             SDL_SetWindowPosition(W1->Window,640,480);
//             SDL_SetWindowPosition(W2->Window,0,0);
//             SDL_SetWindowPosition(W3->Window,0,480);
//             SDL_SetWindowPosition(W4->Window,640,0);
//         }
//         if(Engine->Input.KeysDown[K_S])
//         {
//             CreateMonster(WH,Engine);
//         }
//         RunEngine(Engine);
//         RenderMWindow(GetMWindow(WH[0],Engine),Engine);
//         RenderMWindow(GetMWindow(WH[1],Engine),Engine);
//         RenderMWindow(GetMWindow(WH[2],Engine),Engine);
//         RenderMWindow(GetMWindow(WH[3],Engine),Engine);
//     }
//     return(0);
// }

void ApplyPhysics(Actor* Actor)
{
    CADTest* CD = (CADTest*)Actor->CustomData;
    Actor->Position.X += CD->Physics.Velocity.X;
    Actor->Position.Y += CD->Physics.Velocity.Y;
    CD->Physics.Velocity.X *= CD->Physics.Drag;
    CD->Physics.Velocity.Y *= CD->Physics.Drag;
}

void PlayerRoutine(Actor* Actor, Engine* Engine)
{
    CADTest* CD = (CADTest*)Actor->CustomData;
    Window* W = GetMWindow(0,Engine);
    if(Engine->Input.KeysDown[K_UP])
    {
        CD->Physics.Velocity.Y -= CD->Physics.MoveSpeed;
    }
    if(Engine->Input.KeysDown[K_DOWN])
    {
        CD->Physics.Velocity.Y += CD->Physics.MoveSpeed;
    }
    if(Engine->Input.KeysDown[K_LEFT])
    {
        CD->Physics.Velocity.X -= CD->Physics.MoveSpeed;
    }
    if(Engine->Input.KeysDown[K_RIGHT])
    {
        CD->Physics.Velocity.X += CD->Physics.MoveSpeed;
    }

    if(Actor->Position.X < 0)
    {
        Actor->Position.X += W->Dimensions.X;
    }
    if(Actor->Position.Y < 0)
    {
        Actor->Position.Y += W->Dimensions.Y;
    }
    if(Actor->Position.X+17 > W->Dimensions.X)
    {
        //Actor->Position.X -= 640;
        ResizeMWindow(W,Actor->Position.X+16,W->Dimensions.Y);
        W->Dimensions.X = Actor->Position.X+16;
    }
    if(Actor->Position.Y+17 > W->Dimensions.Y)
    {
        //Actor->Position.Y -= 480;
        ResizeMWindow(W,W->Dimensions.X,Actor->Position.Y+16);
        W->Dimensions.Y = Actor->Position.Y+16;
    }

    if(!(Engine->Clock.TotalTicks % 2))
    {
        if(W->Dimensions.X > 640)
        {
            W->Dimensions.X--;
        }
        if(W->Dimensions.Y > 480)
        {
            W->Dimensions.Y--;
        }
        ResizeMWindow(W,W->Dimensions.X,W->Dimensions.Y);
    }
    

    ApplyPhysics(Actor);

    Sprite* S = GetSprite(GetSpriteByName("Player",W,Engine),W,Engine);
    S->RenderParameters.Position.X = Actor->Position.X;
    S->RenderParameters.Position.Y = Actor->Position.Y;
}

Sprite* CreateTestSprite(char* Name, Vector2 Dimensions, Vector4 Origin, Vector2 Position, Window* Window, Texture* Texture, Engine* Engine)
{
    Sprite* S = GetSprite(CreateSprite(Name,Window,Engine),Window,Engine);
    S->TextureReference = Texture->ReferenceIndex;
    S->TextureID = Texture->ID;
    S->RenderParameters.Dimensions.X = Dimensions.X; S->RenderParameters.Dimensions.Y = Dimensions.Y;
    S->RenderParameters.Origin.X = Origin.X; S->RenderParameters.Origin.Y = Origin.Y; S->RenderParameters.Origin.Z = Origin.Z; S->RenderParameters.Origin.W = Origin.W;
    S->RenderParameters.Position.X = Position.X; S->RenderParameters.Position.Y = Position.Y;
    S->RenderParameters.Transparency = 255;
    return(S);
}

Window* CreateTestWindow(char* Name, int x, int y, int w, int h, Engine* Engine)
{
    char Buffer[STRING_BUFFER_SIZE] = "\0";
    Vector2 D = {w,h};
    Vector2 P = {x,y};
    return(GetMWindow(CreateMWindow(Name,GetAssetPath("Assets/Images/Icon.png",Buffer,Engine),D,P,SDL_WINDOW_SHOWN,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC,Engine),Engine));
}

void InitGame(Engine* Engine)
{
    int XS = 640;
    int YS = 480;
    char Buffer[STRING_BUFFER_SIZE];
    Window* W1 = CreateTestWindow("MOBSCE Test | Upper Left",100,100,XS,YS,Engine);
    Texture* T1 = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Backgrounds/SuperEvilBG.png",Buffer,Engine),"Background",false,0,NULL,W1,Engine),W1,Engine);
    CreateTestSprite("BG Upper Left",(Vector2){XS,YS},(Vector4){0,0,XS,YS},(Vector2){0,0},W1,T1,Engine);

    CADTest* CAD = calloc(1,sizeof(CADTest));

    Sprite* UL = GetSprite(CreateSprite("Player",W1,Engine),W1,Engine);
    Texture* ULT = GetTexture(CreateTexture(GetAssetPath("Assets/Images/Sprites/Player.png",Buffer,Engine),"Player",false,0,NULL,W1,Engine),W1,Engine);
    UL->RenderParameters.Dimensions.X = 16; UL->RenderParameters.Dimensions.Y = 16;
    UL->RenderParameters.Origin.X = 0; UL->RenderParameters.Origin.Y = 0; UL->RenderParameters.Origin.Z = 16; UL->RenderParameters.Origin.W = 16;
    UL->RenderParameters.Position.Z = 1;
    UL->TextureID = ULT->ID;
    UL->TextureReference = ULT->ReferenceIndex;
    UL->RenderParameters.Visible = true;

    CAD->Physics.Drag = 0.99;
    CAD->Physics.Friction = 0.90;
    CAD->Physics.MoveSpeed = 0.5;
    Actor* A = GetActor(CreateActor("Player",&PlayerRoutine,CAD,Engine),Engine);

    CreateTimer("Timer",TMR_T_LOOP,TMR_UT_FRAMES,60,Engine);
}

int main(int argc, char* argv[])
{
    char Buffer[STRING_BUFFER_SIZE] = "\0";
    Engine* Engine = InitEngine(ERROR_SHOW_ALL,WARNING_SHOW_ALL,true,true);
    InitGame(Engine);
    
    while(Engine->Running)
    {
        
        for(int i = 0; i < EVENT_QUEUE_SIZE; i++)
        {
            if(Engine->Events[i].type == SDL_QUIT)
            {
                CleanupEngine(Engine);
                break;
            }
        }
        if(Engine->Input.KeysUp[K_ESCAPE])
        {
            CleanupEngine(Engine);
            break;
        }
        if(Engine->Input.KeysUp[K_R])
        {
            CleanupEngine(Engine);
            Engine = InitEngine(ERROR_SHOW_ALL,WARNING_SHOW_ALL,true,true);
            InitGame(Engine);
        }
        if(Engine->Input.KeysDown[K_S])
        {
            for(int i = 0; i < 101; i++)
            {
                CreateActor("Blank",NULL,NULL,Engine);
            }
        }
        if(Engine->Input.KeysDown[K_K])
        {
            for(int i = 0; i < 101; i++)
            {
                handle A = GetActorByName("Blank",Engine);
                if(A != SENTINEL_HANDLE)
                {
                    DestroyActor(GetActor(A,Engine),Engine);
                }
            }
        }
        RunEngine(Engine);
        Timer* T = GetTimer(GetTimerByName("Timer",Engine),Engine);
        printf("Used Actors: %d, Used References: %d, Allocated Actors: %d, Allocated References: %d, Timer: %d\r",Engine->Actors.UsedElements,Engine->ActorReferences.UsedElements,Engine->Actors.AllocatedElements,Engine->ActorReferences.AllocatedElements,T->Counter);
        RenderMWindow(GetMWindow(0,Engine),Engine);
    }
    return(0);
}