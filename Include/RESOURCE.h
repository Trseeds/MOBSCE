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
typedef struct Texture Texture;

typedef struct Palette Palette;

#define STRING_BUFFER_SIZE 5120

typedef struct Pool {
	void* BasePointer; //Points to element zero of the allocation.
	sysuint ElementSize; //How big each element is.
	sysuint AllocatedElements; //How many elements large is the allocation.
	sysuint UsedElements; //How many elements are alive.
	sysuint AllocationThreshold; //How many elements does the pool grow/shrink by.
	bool PointerElements; //Are the elements pointers.
	void (*FreeFunction)(void*); //Called blindly on an element upon death.
} Pool;

//Internal
//Allocates and returns zeroed out memory. Preferred implementation uses OS page allocator but the heap is available as well.
void* OSMemoryAllocate(size_t Size);

//Internal
//Frees memory.
void OSMemoryFree(void* Pointer, size_t Size);

//Internal
//Sorts NULLs to the end of the array.
int QSCompactPointerPool(const void* X, const void* Y);

//Internal
//Sorts dead objects to the end of the array.
int QSCompactObjectPool(const void* X, const void* Y);

//Internal
//Sorts sprites by their Z position before rendering so long as Engine.SpriteZResortNeeded is set.
int QSSortSpritesByZ(const void* X, const void* Y);

//Internal
//Returns true if Pool needs more memory to contain the requested amount of elements.
bool PoolMustExpand(Pool* Pool);

//Internal
//Returns true if Pool has no living elements within the last AllocationThreshold sized chunk of its allocation.
bool PoolCanBeShrunk(Pool* Pool);

//Internal
//Returns true if Pool has no non-NULL pointers within the last AllocationThreshold sized chunk of its allocation.
bool ReferencePoolCanBeShrunk(Pool* Pool);

//Internal
//Returns the first dead element found in a linear search of Pool.
void* FindOpenResourceSpace(Pool* Pool);

//Internal
//Returns the first NULL pointer found in a linear search of Pool.
sysuint FindOpenReferenceSpace(Pool* Pool);

//Internal
//Updates the elements in References to point to the correct elements in Objects.
void RebuildReferences(Pool* Objects, Pool* References);

//Internal
//Fills Pool with new state.
int8 InitPool(Pool* Pool, Engine* Engine);

//Internal
//Extends Pool.
int8 ExtendPool(Pool* Pool, Engine* Engine);

//Internal
//Shrinks Pool.
int8 ShrinkPool(Pool* Pool, Engine* Engine);

//Internal
//Zeroes out and frees the allocation of Pool.
int8 CleanupPool(Pool* Pool, Engine* Engine);




//Internal
//Creates and returns a new object and manages pool state.
void* CreateObject(Pool* Objects, Pool* References, Engine* Engine);

//Public
//Creates a sound object and returns a handle to it.
handle CreateSound(char* File, char* OName, Engine* Engine);

//Public
//Creates a music object and returns a handle to it.
handle CreateMusic(char* File, char* OName, Engine* Engine);

//Public
//Creates a texture object and returns a handle to it. If paletting, NumberOfPalettes should specify the length of Palettes. It is safe to destroy Palettes after calling.
handle CreateTexture(char* File, char* OName, bool IsPaletted, uint8 NumberOfPalettes, Palette* Palettes, Window* Window, Engine* Engine);

//Public
//Creates a sprite object and returns a handle to it.
handle CreateSprite(char* OName, Window* Window, Engine* Engine);

//Public
//Creates an actor object and returns a handle to it. CustomData can be NULL. CustomData is entirely user managed. It is safe to destroy CustomData during engine runtime.
handle CreateActor(char* OName, void (*Routine)(struct Actor*, Engine*), void* CustomData, Engine* Engine);

//Public
//Creates a timer object and returns a handle to it.
handle CreateTimer(char* OName, uint8 TimerType, uint8 UnitType, uint64 StopAt, Engine* Engine);

//Internal
//Creates a gamepad object and returns a handle to it.
handle CreateGamepad(SDL_GameController* Controller, Engine* Engine);





//Public
//Defined by the user. Recieves a pointer to an actor and is responsible for cleaning up CustomData and any other related data upon death of an actor. Do NOT free ActorPtr!
void ActorFreeFunction(void* ActorPtr);

//Internal
//Frees Ptr
void WindowFreeFunction(void* Ptr);

//Internal
//Frees Ptr
void TextureFreeFunction(void* Ptr);

//Internal
//Frees Ptr
void SoundFreeFunction(void* Ptr);

//Internal
//Frees Ptr
void MusicFreeFunction(void* Ptr);

//Internal
//Frees Ptr
void GamepadFreeFunction(void* Ptr);





//Internal
//Zeroes out the header of Object and manages pool state.
void DestroyObject(Pool* Objects, Pool* References, Object* Object, Engine* Engine);

//Public
//Destroys DSound.
void DestroySound(Sound* DSound, Engine* Engine);

//Public
//Destroys DMusic.
void DestroyMusic(Music* DMusic, Engine* Engine);

//Public
//Destroys DTexture.
void DestroyTexture(Texture* DTexture, Window* Window, Engine* Engine);

//Public
//Destroys DSprite.
void DestroySprite(Sprite* DSprite, Window* Window, Engine* Engine);

//Public
//Destroys DActor and calls ActorFreeFunction.
void DestroyActor(Actor* DActor, Engine* Engine);

//Public
//Destroys DTimer.
void DestroyTimer(Timer* DTimer, Engine* Engine);

//Internal
//Destroys DGamepad.
void DestroyGamepad(Gamepad* DGamepad, Engine* Engine);





//Internal
//Linearly searches through Objects. The search condition is if MemberSize bytes from Element+MemberOffset are equal to MemberValue. Returns a handle to the found object.
handle GetObjectByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Pool* Objects);

//Public
//Linearly searches for a sound with name Name and returns a handle to it.
handle GetSoundByName(char* Name, Engine* Engine);

//Public
//Linearly searches for a sound with id ID and returns a handle to it.
handle GetSoundByID(id ID, Engine* Engine);

//Public
//Linearly searches for a sound with file File and returns a handle to it.
handle GetSoundByFile(char* File, Engine* Engine);

//Public
//Linearly searches for a music with name Name and returns a handle to it.
handle GetMusicByName(char* Name, Engine* Engine);

//Public
//Linearly searches for a music with id ID and returns a handle to it.
handle GetMusicByID(id ID, Engine* Engine);

//Public
//Linearly searches for a music with file File and returns a handle to it.
handle GetMusicByFile(char* File, Engine* Engine);

//Public
//Linearly searches for a texture with name OName and returns a handle to it.
handle GetTextureByName(char* OName, Window* Window, Engine* Engine);

//Public
//Linearly searches for a texture with id ID and returns a handle to it.
handle GetTextureByID(id ID, Window* Window, Engine* Engine);

//Public
//Linearly searches for a texture with file File and returns a handle to it.
handle GetTextureByFile(char* File, Window* Window, Engine* Engine);

//Public
//Linearly searches for a sprite with name OName and returns a handle to it.
handle GetSpriteByName(char* OName, Window* Window, Engine* Engine);

//Public
//Linearly searches for a sprite with id ID and returns a handle to it.
handle GetSpriteByID(id ID, Window* Window, Engine* Engine);

//Public
//Linearly searches through the sprites of Window. The search condition is if MemberSize bytes from Element+MemberOffset are equal to MemberValue. Returns a handle to the found sprite.
handle GetSpriteByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Window* Window, Engine* Engine);

//Public
//Linearly searches for an actor with name Name and returns a handle to it.
handle GetActorByName(char* Name, Engine* Engine);

//Public
//Linearly searches for an actor with id ID and returns a handle to it.
handle GetActorByID(id ID, Engine* Engine);

//Public
//Linearly searches for an actor. The search condition is if MemberSize bytes from Element+MemberOffset are equal to MemberValue. Returns a handle to the found actor.
handle GetActorByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Engine* Engine);

//Public
//Linearly searches for a timer with name Name and returns a handle to it.
handle GetTimerByName(char* Name, Engine* Engine);

//Public
//Linearly searches for a timer with id ID and returns a handle to it.
handle GetTimerByID(id ID, Engine* Engine);

//Public
//Linearly searches for a timer. The search condition is if MemberSize bytes from Element+MemberOffset are equal to MemberValue. Returns a handle to the found timer.
handle GetTimerByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Engine* Engine);

#endif