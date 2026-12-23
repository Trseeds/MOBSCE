#ifndef RESOURCE_H
#define RESOURCE_H

#include "TYPES.h"

typedef struct Object Object;
typedef struct Window Window;
typedef struct Sound Sound;
typedef struct Music Music;
typedef struct Actor Actor;
typedef struct Sprite Sprite;
typedef struct Timer Timer;
typedef struct Gamepad Gamepad;
typedef struct Sound Sound;
typedef struct Music Music;
typedef struct Texture Texture;

typedef struct Palette Palette;

#define STRING_BUFFER_SIZE 5120

typedef struct Pool {
	void* BasePointer;
	sysuint ElementSize;
	sysuint AllocatedElements;
	sysuint UsedElements;
	sysuint AllocationThreshold;
	bool PointerElements;
	void (*FreeFunction)(void*);
} Pool;

//misc
void* OSMemoryAllocate(size_t Size);
void OSMemoryFree(void* Pointer, size_t Size);
int QSCompactPointerPool(const void* X, const void* Y);
int QSCompactObjectPool(const void* X, const void* Y);
int QSSortSpritesByZ(const void* X, const void* Y);
bool PoolMustExpand(Pool* Pool);
bool PoolCanBeShrunk(Pool* Pool);
bool ReferencePoolCanBeShrunk(Pool* Pool);
void* FindOpenResourceSpace(Pool* Pool);
sysuint FindOpenReferenceSpace(Pool* Pool);
void RebuildReferences(Pool* Objects, Pool* References);
int8 InitPool(Pool* Pool, Engine* Engine);
int8 ExtendPool(Pool* Pool, Engine* Engine);
int8 ShrinkPool(Pool* Pool, Engine* Engine);
int8 CleanupPool(Pool* Pool, Engine* Engine);

//create
void* CreateObject(Pool* Objects, Pool* References, Engine* Engine);
handle CreateSound(char* File, char* OName, Engine* Engine);
handle CreateMusic(char* File, char* OName, Engine* Engine);
handle CreateTexture(char* File, char* OName, bool IsPaletted, uint8 NumberOfPalettes, Palette* Palettes, Window* Window, Engine* Engine);
handle CreateSprite(char* OName, Window* Window, Engine* Engine);
handle CreateActor(char* OName, void (*Routine)(struct Actor*, Engine*), void* CustomData, Engine* Engine);
handle CreateTimer(char* OName, uint8 TimerType, uint8 UnitType, uint64 StopAt, Engine* Engine);
handle CreateGamepad(SDL_GameController* Controller, Engine* Engine);

//free
void WindowFreeFunction(void* Ptr);
void ActorFreeFunction(void* ActorPtr);
void TextureFreeFunction(void* Ptr);
void SoundFreeFunction(void* Ptr);
void MusicFreeFunction(void* Ptr);
void GamepadFreeFunction(void* Ptr);

//destroy
void DestroyObject(Pool* Objects, Pool* References, Object* Object, Engine* Engine);
void DestroySound(Sound* DSound, Engine* Engine);
void DestroyMusic(Music* DMusic, Engine* Engine);
void DestroyTexture(Texture* DTexture, Window* Window, Engine* Engine);
void DestroySprite(Sprite* DSprite, Window* Window, Engine* Engine);
void DestroyActor(Actor* DActor, Engine* Engine);
void DestroyTimer(Timer* DTimer, Engine* Engine);
void DestroyGamepad(Gamepad* DGamepad, Engine* Engine);

//find
handle GetObjectByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Pool* Objects);
handle GetSoundByName(char* Name, Engine* Engine);
handle GetSoundByID(id ID, Engine* Engine);
handle GetSoundByFile(char* File, Engine* Engine);
handle GetMusicByName(char* Name, Engine* Engine);
handle GetMusicByID(id ID, Engine* Engine);
handle GetMusicByFile(char* File, Engine* Engine);
handle GetTextureByName(char* OName, Window* Window, Engine* Engine);
handle GetTextureByID(id ID, Window* Window, Engine* Engine);
handle GetTextureByFile(char* File, Window* Window, Engine* Engine);
handle GetSpriteByName(char* OName, Window* Window, Engine* Engine);
handle GetSpriteByID(id ID, Window* Window, Engine* Engine);
handle GetSpriteByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Window* Window, Engine* Engine);
handle GetActorByName(char* Name, Engine* Engine);
handle GetActorByID(id ID, Engine* Engine);
handle GetActorByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Engine* Engine);
handle GetTimerByName(char* Name, Engine* Engine);
handle GetTimerByID(id ID, Engine* Engine);
handle GetTimerByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Engine* Engine);

#endif