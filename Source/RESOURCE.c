#include "MOBSCE.h"
#if !USE_HEAP
    #ifdef _WIN32
        #include <windows.h>
        void* OSMemoryAllocate(size_t Size)
        {
            if(Size == 0)
            {
                return(NULL);
            }
            return(VirtualAlloc(NULL,Size,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        }
        void OSMemoryFree(void* Pointer, size_t Size)
        {
            if(Size == 0 || Pointer == NULL)
            {
                return;
            }
            VirtualFree(Pointer,0,MEM_RELEASE);
        }
    #elif defined(__unix__) || defined(__APPLE__)
        #include <sys/mman.h>
        #if defined(MAP_ANONYMOUS)
            #define OS_MAP_ANON MAP_ANONYMOUS
        #elif defined(MAP_ANON)
            #define OS_MAP_ANON MAP_ANON
        #else
            #error "Unable to configure anonymous memory mapping. Switch to heap based allocation with USE_HEAP in MOBSCE.h."
        #endif
        void* OSMemoryAllocate(size_t Size)
        {
            if(Size == 0)
            {
                return(NULL);
            }
            void* Pointer = mmap(NULL,Size,PROT_READ|PROT_WRITE,MAP_PRIVATE|OS_MAP_ANON,-1,0);
            if(Pointer == MAP_FAILED)
            {
                return(NULL);
            }
            return(Pointer);
        }
        void OSMemoryFree(void* Pointer, size_t Size)
        {
            if(Size == 0 || Pointer == NULL)
            {
                return;
            }
            munmap(Pointer,Size);
        }
    #else
        #error "Unknown operating system! Unable to configure memory allocation. Switch to heap based allocation with USE_HEAP in MOBSCE.h."
    #endif
#else  
        void* OSMemoryAllocate(size_t Size)
        {
            if(Size == 0)
            {
                return(NULL);
            }
            return(calloc(1,Size));
        }

        void OSMemoryFree(void* Pointer, size_t Size)
        {
            if(Size == 0 || Pointer == NULL)
            {
                return;
            }
            free(Pointer);
        }
#endif


int QSCompactPointerPool(const void* X, const void* Y)
{
    const void* NX = *(const void**)X;
    const void* NY = *(const void**)Y;
    if(NX == NULL && NY == NULL)
    {
        return(0);
    }
    if(NX != NULL && NY != NULL)
    {
        return(0);
    }
    if(NX == NULL)
    {
        return(1);
    }
    if(NY == NULL)
    {
        return(-1);
    }
    return(0);
}

int QSCompactObjectPool(const void* X, const void* Y)
{
    const bool NX = *(bool*)X;
    const bool NY = *(bool*)Y;
    if(NX == false && NY == false)
    {
        return(0);
    }
    if(NX != false && NY != false)
    {
        return(0);
    }
    if(NX == false)
    {
        return(1);
    }
    if(NY == false)
    {
        return(-1);
    }
    return(0);
}

int QSSortSpritesByZ(const void* X, const void* Y)
{
    const bool NX = *(bool*)X;
    const bool NY = *(bool*)Y;
    const int32 SPR1Z = ((Sprite*)X)->RenderParameters.Position.Z;
    const int32 SPR2Z = ((Sprite*)Y)->RenderParameters.Position.Z;
    if(NX == false && NY == false)
    {
        return(0);
    }
    if(NX == false)
    {
        return(1);
    }
    if(NY == false)
    {
        return(-1);
    }
    
    if(SPR1Z == SPR2Z)
    {
        return(0);
    }
    if(SPR1Z < SPR2Z)
    {
        return(-1);
    }
    if(SPR1Z > SPR2Z)
    {
        return(1);
    }
    return(0);
}

bool PoolMustExpand(Pool* Pool)
{
    return(Pool->UsedElements+1 > Pool->AllocatedElements);
}

bool PoolCanBeShrunk(Pool* Pool)
{
    return((Pool->AllocatedElements - Pool->UsedElements) >= Pool->AllocationThreshold && (Pool->AllocatedElements - Pool->AllocationThreshold) >= Pool->AllocationThreshold);
}

bool ReferencePoolCanBeShrunk(Pool* Pool)
{
    if(PoolCanBeShrunk(Pool))
    {
        sysuint StartAt = Pool->AllocatedElements - Pool->AllocationThreshold;
        sysuint StopAt  = Pool->AllocatedElements;
        void** RP = (void**)Pool->BasePointer;
        for(sysuint i = StartAt; i < StopAt; i++)
        {
            if(RP[i] != NULL)
            {
                return(false);
            }
        }
        return(true);
    }
    return(false);
}

void* FindOpenResourceSpace(Pool* Pool)
{
    for(sysuint i = 0; i < Pool->AllocatedElements; i++)
    {
        if(!((Object*)(Pool->BasePointer+(i*Pool->ElementSize)))->IsUsed)
        {
            return(Pool->BasePointer+(i*Pool->ElementSize));
        }
    }
    return(NULL);
}

sysuint FindOpenReferenceSpace(Pool* Pool)
{
    void** RealPointer = (void**)Pool->BasePointer;
    for(sysuint i = 0; i < Pool->AllocatedElements; i++)
    {
        if(!RealPointer[i])
        {
            return(i);
        }
    }
    return(SENTINEL_HANDLE);
}

void RebuildReferences(Pool* Objects, Pool* References)
{
    Object** RP = (Object**)References->BasePointer;
    for(sysuint i = 0; i < Objects->AllocatedElements; i++)
    {
        Object* O = (Object*)(Objects->BasePointer+(i*Objects->ElementSize));
        if(O->IsUsed)
        {
            RP[O->ReferenceIndex] = O;
        }
    }
}

int8 InitPool(Pool* Pool, Engine* Engine)
{
    const char Name[] = "InitPool";
    const char Parameters[] = "(Pool* Pool: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(Pool)
        {
            Pool->BasePointer = OSMemoryAllocate(Pool->AllocationThreshold*Pool->ElementSize);
            if(!Pool->BasePointer)
            {
                Error Error = {ERROR_MEMORY,"\0","Failed to allocate memory!","\0","\0"};
                snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Pool,Engine);
                snprintf(Error.Description,STRING_BUFFER_SIZE,"OSMemoryAllocate failed and returned 0x%p",Pool->BasePointer);
                ThrowError(&Error,Engine);
                return(ERROR_MEMORY);
            }

            Pool->AllocatedElements = Pool->AllocationThreshold;
            Pool->UsedElements = 0;
            return(RETURN_SUCCESS);
        }
        Error Error = {ERROR_INVALID_PARAMETER,"\0","Invalid pool!","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Pool,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"Caller passed in an invalid pool. If this was not you, file a bug report. If it was you, stop.");
        ThrowError(&Error,Engine);
        return(ERROR_INVALID_PARAMETER);
    }
    return(ERROR_INVALID_ENGINE);
}

int8 ExtendPool(Pool* Pool, Engine* Engine)
{
    const char Name[] = "ExtendPool";
    const char Parameters[] = "(Pool* Pool: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(Pool && Pool->BasePointer)
        {
            void* OldPtr = Pool->BasePointer;
            sysuint OldSize = Pool->AllocatedElements*Pool->ElementSize;
            sysuint NewSize = (Pool->AllocatedElements+Pool->AllocationThreshold)*Pool->ElementSize;
            Pool->BasePointer = OSMemoryAllocate(NewSize);
            if(!Pool->BasePointer)
            {
                Error Error = {ERROR_MEMORY,"\0","Failed to allocate memory!","\0","\0"};
                snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Pool,Engine);
                snprintf(Error.Description,STRING_BUFFER_SIZE,"OSMemoryAllocate failed and returned 0x%p",Pool->BasePointer);
                ThrowError(&Error,Engine);
                return(ERROR_MEMORY);
            }

            memcpy(Pool->BasePointer,OldPtr,OldSize);
            OSMemoryFree(OldPtr,OldSize);
            Pool->AllocatedElements += Pool->AllocationThreshold;

            return(RETURN_SUCCESS);
        }
        Error Error = {ERROR_INVALID_PARAMETER,"\0","Invalid pool!","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Pool,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"Caller passed in an invalid pool. If this was not you, file a bug report. If it was you, stop.");
        ThrowError(&Error,Engine);
        return(ERROR_INVALID_PARAMETER);
    }
    return(ERROR_INVALID_ENGINE);
}

int8 ShrinkPool(Pool* Pool, Engine* Engine)
{
    const char Name[] = "ShrinkPool";
    const char Parameters[] = "(Pool* Pool: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(Pool && Pool->BasePointer)
        {
            void* OldPtr = Pool->BasePointer;
            sysuint OldSize = Pool->AllocatedElements*Pool->ElementSize;
            sysuint NewSize = (Pool->AllocatedElements-Pool->AllocationThreshold)*Pool->ElementSize;
            Pool->BasePointer = OSMemoryAllocate(NewSize);
            if(!Pool->BasePointer)
            {
                Error Error = {ERROR_MEMORY,"\0","Failed to allocate memory!","\0","\0"};
                snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Pool,Engine);
                snprintf(Error.Description,STRING_BUFFER_SIZE,"OSMemoryAllocate failed and returned 0x%p",Pool->BasePointer);
                ThrowError(&Error,Engine);
                return(ERROR_MEMORY);
            }

            memcpy(Pool->BasePointer,OldPtr,NewSize);
            OSMemoryFree(OldPtr,OldSize);
            Pool->AllocatedElements -= Pool->AllocationThreshold;

            return(RETURN_SUCCESS);
        }
        Error Error = {ERROR_INVALID_PARAMETER,"\0","Invalid pool!","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Pool,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"Caller passed in an invalid pool. If this was not you, file a bug report. If it was you, stop.");
        ThrowError(&Error,Engine);
        return(ERROR_INVALID_PARAMETER);
    }
    return(ERROR_INVALID_ENGINE);
}

int8 CleanupPool(Pool* Pool, Engine* Engine)
{
    const char Name[] = "CleanupPool";
    const char Parameters[] = "(Pool* Pool: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(Pool && Pool->BasePointer)
        {   
            for(sysuint i = 0; i < Pool->AllocatedElements; i++)
            {
                void* Element = Pool->BasePointer+(i*Pool->ElementSize);
                if(!Pool->PointerElements)
                {
                    if(Pool->FreeFunction)
                    {
                        if(((Object*)Element)->IsUsed)
                        {
                            Pool->FreeFunction(Element);
                        }
                    }
                }
                else
                {
                    if(Pool->FreeFunction)
                    {
                        Pool->FreeFunction(*(void**)Element);
                    }
                }
            }
            sysuint PoolSize = Pool->ElementSize*Pool->AllocatedElements;
            OSMemoryFree(Pool->BasePointer,PoolSize);
            return(RETURN_SUCCESS);
        }
        Error Error = {ERROR_INVALID_PARAMETER,"\0","Invalid pool!","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Pool,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"Caller passed in an invalid pool. If this was not you, file a bug report. If it was you, stop.");
        ThrowError(&Error,Engine);
        return(ERROR_INVALID_PARAMETER);
    }
    return(ERROR_INVALID_ENGINE);
}

//create ==============================================================================================================================================================================================================
void* CreateObject(Pool* Objects, Pool* References, Engine* Engine)
{
    if(Engine)
    {
        if(PoolMustExpand(References))
        {
            ExtendPool(References,Engine);
        }
        if(PoolMustExpand(Objects))
        {
            ExtendPool(Objects,Engine);
            qsort(Objects->BasePointer,Objects->AllocatedElements,Objects->ElementSize,QSCompactObjectPool);
            RebuildReferences(Objects,References);
        }

        Object* NewObject = FindOpenResourceSpace(Objects);
        NewObject->ReferenceIndex = FindOpenReferenceSpace(References);
        ((void**)(References->BasePointer))[NewObject->ReferenceIndex] = NewObject;
        NewObject->IsUsed = true;
        NewObject->ID = GetNewObjectID(Engine);
        Objects->UsedElements++;
        References->UsedElements++;
        return(NewObject);
    }
    return(NULL);
}

handle CreateSound(char* File, char* OName, Engine* Engine)
{
    const char Name[] = "CreateSound";
    const char Parameters[] = "(char* File: \"%s\", char* OName: \"%s\", Engine* Engine: 0x%p)";
    if(Engine)
    {
        Mix_Chunk* SoundT = Mix_LoadWAV(File);
        if(!SoundT)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Could not create sound.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,File,OName,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"Mix_LoadWAV failed and returned 0x%p.",SoundT);
            ThrowWarning(&Error,Engine);
            return(SENTINEL_HANDLE);
        }

        Sound* S = CreateObject(&Engine->Audio.Sounds,&Engine->Audio.SoundReferences,Engine);
        S->Sound = SoundT;
        strncpy(S->Name,OName,OBJECT_NAME_SIZE);
        S->Name[OBJECT_NAME_SIZE-1] = '\0';
        strncpy(S->File,File,STRING_BUFFER_SIZE);
        S->File[STRING_BUFFER_SIZE-1] = '\0';
        return(S->ReferenceIndex);
    }
    return(SENTINEL_HANDLE);
}

handle CreateMusic(char* File, char* OName, Engine* Engine)
{
    const char Name[] = "CreateMusic";
    const char Parameters[] = "(char* File: \"%s\", char* OName: \"%s\", Engine* Engine: 0x%p)";
    if(Engine)
    {
        Mix_Music* MusicT = Mix_LoadMUS(File);
        if(!MusicT)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Could not create music.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,File,OName,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"Mix_LoadMUS failed and returned 0x%p.",MusicT);
            ThrowWarning(&Error,Engine);
            return(SENTINEL_HANDLE);
        }

        Music* M = CreateObject(&Engine->Audio.Musics,&Engine->Audio.MusicReferences,Engine);
        M->Music = MusicT;
        strncpy(M->Name,OName,OBJECT_NAME_SIZE);
        M->Name[OBJECT_NAME_SIZE-1] = '\0';
        strncpy(M->File,File,STRING_BUFFER_SIZE);
        M->File[STRING_BUFFER_SIZE-1] = '\0';
        return(M->ReferenceIndex);
    }
    return(SENTINEL_HANDLE);
}

handle CreateTexture(char* File, char* OName, bool IsPaletted, uint8 NumberOfPalettes, Palette* Palettes, Window* Window, Engine* Engine)
{
    const char Name[] = "CreateTexture";
    const char Parameters[] = "(char* File: \"0x%s\", char* OName: \"0x%s\", bool IsPaletted: %d, uint8 NumberOfPalettes: %d, Palette* Palettes: 0x%p, Window* Window: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(!Window)
        {
            Error Error = {WARNING_INVALID_PARAMETER,"\0","Window is invalid.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,File,OName,Window,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"Window is NULL.");
            ThrowWarning(&Error,Engine);
            return(SENTINEL_HANDLE);
        }
        if(!Window->Renderer)
        {
            Error Error = {WARNING_INVALID_PARAMETER,"\0","Window renderer is invalid.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,File,OName,IsPaletted,NumberOfPalettes,Palettes,Window,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"Renderer is NULL.");
            ThrowWarning(&Error,Engine);
            return(SENTINEL_HANDLE);
        }
        SDL_Surface* S = IMG_Load(File);
        if(!S)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Could not create surface.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,File,OName,IsPaletted,NumberOfPalettes,Palettes,Window,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"IMG_Load failed and returned 0x%p.",S);
            ThrowWarning(&Error,Engine);
            return(SENTINEL_HANDLE);
        }
        SDL_Texture* TextureT = SDL_CreateTextureFromSurface(Window->Renderer,S);
        if(!TextureT)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Could not create texture.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,File,OName,IsPaletted,NumberOfPalettes,Palettes,Window,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL_CreateTextureFromSurface failed and returned 0x%p.",TextureT);
            ThrowWarning(&Error,Engine);
            return(SENTINEL_HANDLE);
        }
        SDL_SetTextureBlendMode(TextureT, SDL_BLENDMODE_BLEND);

        Texture* T = CreateObject(&Window->Textures,&Window->TextureReferences,Engine);
        T->Texture = TextureT;

        if(IsPaletted)
        {
            if(NumberOfPalettes > 0)
            {
                if(Palettes != NULL)
                {
                    T->IsPaletted = IsPaletted;
                    T->NumberOfPalettes = NumberOfPalettes;
                    for(int i = 0; i < NumberOfPalettes; i++)
                    {
                        int ResultP = SDL_SetPaletteColors(S->format->palette,(SDL_Color*)Palettes[i].Colors,0,Palettes[i].NumberOfColors);
                        if(ResultP < 0)
                        {
                            Error Error = {WARNING_SDL_FAILURE,"\0","Failed to set surface palette.","\0","\0"};
                            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,File,OName,IsPaletted,NumberOfPalettes,Palettes,Window,Engine);
                            snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL_SetPaletteColors returned %d.",ResultP);
                            ThrowWarning(&Error,Engine);
                        }
                        SDL_Texture* Variant = SDL_CreateTextureFromSurface(Window->Renderer,S);
                        if(!Variant)
                        {
                            Error Error = {WARNING_SDL_FAILURE,"\0","Could not create texture variant.","\0","\0"};
                            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,File,OName,IsPaletted,NumberOfPalettes,Palettes,Window,Engine);
                            snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL_CreateTextureFromSurface failed and returned 0x%p.",Variant);
                            ThrowWarning(&Error,Engine);
                            return(SENTINEL_HANDLE);
                        }
                        SDL_SetTextureBlendMode(Variant, SDL_BLENDMODE_BLEND);
                        T->TextureVariants[i] = Variant;
                    }
                }
                else
                {
                    Error Error = {WARNING_INVALID_PARAMETER,"\0","Texture is paletted but has no palettes.","\0","\0"};
                    snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                    snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,File,OName,IsPaletted,NumberOfPalettes,Palettes,Window,Engine);
                    snprintf(Error.Description,STRING_BUFFER_SIZE,"Palettes is NULL.");
                    ThrowWarning(&Error,Engine);
                }

            }
            else
            {
                Error Error = {WARNING_INVALID_PARAMETER,"\0","Texture is paletted but has no palettes.","\0","\0"};
                snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,File,OName,IsPaletted,NumberOfPalettes,Palettes,Window,Engine);
                snprintf(Error.Description,STRING_BUFFER_SIZE,"You must have at least one palette for paletting.");
                ThrowWarning(&Error,Engine);
            }
        }

        
        SDL_FreeSurface(S);
        strncpy(T->Name,OName,OBJECT_NAME_SIZE);
        T->Name[OBJECT_NAME_SIZE-1] = '\0';
        strncpy(T->File,File,STRING_BUFFER_SIZE);
        T->File[STRING_BUFFER_SIZE-1] = '\0';
        return(T->ReferenceIndex);
    }
    return(SENTINEL_HANDLE);
}

handle CreateSprite(char* OName, Window* Window, Engine* Engine)
{
    const char Name[] = "CreateSprite";
    const char Parameters[] = "(char* Oname: \"%s\", Window* Window: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(!Window)
        {
            Error Error = {WARNING_INVALID_PARAMETER,"\0","Window is invalid.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,OName,Window,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"Window is NULL.");
            ThrowWarning(&Error,Engine);
            return(SENTINEL_HANDLE);
        }
        if(!Window->Renderer)
        {
            Error Error = {WARNING_INVALID_PARAMETER,"\0","Window renderer is invalid.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,OName,Window,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"Renderer is NULL.");
            ThrowWarning(&Error,Engine);
            return(SENTINEL_HANDLE);
        }

        Sprite* S = CreateObject(&Window->Sprites,&Window->SpriteReferences,Engine);
        strncpy(S->Name,OName,OBJECT_NAME_SIZE);
        S->Name[OBJECT_NAME_SIZE-1] = '\0';
        S->WindowReference = Window->ReferenceIndex;
        S->WindowID = Window->ID;
        S->RenderParameters.Visible = true;
        S->RenderParameters.Angle = ANGLE_NOCHANGE;
        S->RenderParameters.Flip = FLIP_NONE;
        S->RenderParameters.Transparency = TRANS_NOCHANGE;
        Color Tint = {TINT_NOCHANGE,TINT_NOCHANGE,TINT_NOCHANGE};
        S->RenderParameters.Tint = Tint;

        Engine->SpriteZResortNeeded = true;
        return(S->ReferenceIndex);
    }
    return(SENTINEL_HANDLE);
}

handle CreateActor(char* OName, void (*Routine)(struct Actor*, Engine*), void* CustomData, Engine* Engine)
{
    if(Engine)
    {
        Actor* A = CreateObject(&Engine->Actors,&Engine->ActorReferences,Engine);
        strncpy(A->Name,OName,OBJECT_NAME_SIZE);
        A->Name[OBJECT_NAME_SIZE-1] = '\0';
        A->Routine = Routine;
        A->CustomData = CustomData;

        return(A->ReferenceIndex);
    }
    return(SENTINEL_HANDLE);
}

handle CreateTimer(char* Name, uint8 TimerType, uint8 UnitType, uint64 StopAt, Engine* Engine)
{
    if(Engine)
    {
        Timer* T = CreateObject(&Engine->Clock.Timers,&Engine->Clock.TimerReferences,Engine);   
        strncpy(T->Name,Name,OBJECT_NAME_SIZE);
        T->Name[OBJECT_NAME_SIZE-1] = '\0';
        T->TimerType = TimerType;
        T->UnitType = UnitType;
        T->StopAt = StopAt;
        T->Counter = 0;

        if(T->TimerType == TMR_T_COUNT_TO)
        {
            if(T->UnitType == TMR_UT_SECONDS)
            {
                T->StopAt = StopAt*1000 + Engine->Clock.RealTimeMS;
            }
            if(T->UnitType == TMR_UT_MILLISECONDS)
            {
                T->StopAt = StopAt + Engine->Clock.RealTimeMS;
            }
        }
        if(T->TimerType == TMR_T_WAIT_UNTIL && T->UnitType == TMR_UT_SECONDS)
        {
            T->StopAt = StopAt*1000;
        }

        return(T->ReferenceIndex);
    }
    return(SENTINEL_HANDLE);
}

handle CreateGamepad(SDL_GameController* Controller, Engine* Engine)
{
    if(Engine)
    {
        Gamepad* G = CreateObject(&Engine->Input.Gamepads,&Engine->Input.GamepadReferences,Engine);   
        G->Gamepad = Controller;
        return(G->ReferenceIndex);
    }
    return(SENTINEL_HANDLE);
}

//free =================================================================================================================================================================================================================
void WindowFreeFunction(void* Ptr)
{
    if(Ptr)
    {
        if(((Window*)(Ptr))->Window)
        {
            SDL_DestroyWindow(((Window*)(Ptr))->Window);
        }
        if(((Window*)(Ptr))->Renderer)
        {
            SDL_DestroyRenderer(((Window*)(Ptr))->Renderer);
        }
    }
}

void TextureFreeFunction(void* Ptr)
{
    if(Ptr)
    {
        if(((Texture*)(Ptr))->Texture)
        {
            SDL_DestroyTexture(((Texture*)(Ptr))->Texture);
        }
    }
}

void SoundFreeFunction(void* Ptr)
{
    if(Ptr)
    {
        if(((Sound*)(Ptr))->Sound)
        {
            Mix_FreeChunk(((Sound*)(Ptr))->Sound);
        }
    }
}

void MusicFreeFunction(void* Ptr)
{
    if(Ptr)
    {
        if(((Music*)(Ptr))->Music)
        {
            Mix_FreeMusic(((Music*)(Ptr))->Music);
        }
    }
}

void GamepadFreeFunction(void* Ptr)
{
    if(Ptr)
    {
        if(((Gamepad*)(Ptr))->Gamepad)
        {
            SDL_GameControllerClose(((Gamepad*)(Ptr))->Gamepad);
        }
    }
}

//destroy ==============================================================================================================================================================================================================
void DestroyObject(Pool* Objects, Pool* References, Object* Object, Engine* Engine)
{
    const char Name[] = "DestroyObject";
    const char Parameters[] = "(Pool* Objects: 0x%p, Pool* References: 0x%p, Object* Object: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(Object && Object->IsUsed)
        {
            if(Object->ReferenceIndex != SENTINEL_HANDLE)
            {
                ((void**)References->BasePointer)[Object->ReferenceIndex] = NULL;
            }
            if(Objects->FreeFunction)
            {
                Objects->FreeFunction(Object);
            }
            memset(Object,0,sizeof(struct Object)); //clears the header, not the actual object. objects are beheaded, not cremated.
            Objects->UsedElements--;
            References->UsedElements--;

            if(PoolCanBeShrunk(Objects))
            {
                qsort(Objects->BasePointer,Objects->AllocatedElements,Objects->ElementSize,QSCompactObjectPool);
                ShrinkPool(Objects,Engine);
                RebuildReferences(Objects,References);
            }
            if(ReferencePoolCanBeShrunk(References))
            {
                ShrinkPool(References,Engine);
            }
            return;
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Invalid object.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Objects,References,Object,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"Object is NULL or dead.");
        ThrowWarning(&Error,Engine);
    }
}

void DestroySound(Sound* DSound, Engine* Engine)
{
    const char Name[] = "DestroySound";
    const char Parameters[] = "(Sound* DSound: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(DSound)
        {   
            DestroyObject(&Engine->Audio.Sounds,&Engine->Audio.SoundReferences,(Object*)DSound,Engine);
            return;
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Invalid sound.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,DSound,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"DSound is NULL.");
        ThrowWarning(&Error,Engine);
    }
}

void DestroyMusic(Music* DMusic, Engine* Engine)
{
    const char Name[] = "DestroyMusic";
    const char Parameters[] = "(Music* DMusic: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(DMusic)
        {   
            DestroyObject(&Engine->Audio.Musics,&Engine->Audio.MusicReferences,(Object*)DMusic,Engine);
            return;
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Invalid music.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,DMusic,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"DMusic is NULL.");
        ThrowWarning(&Error,Engine);
    }
}

void DestroyTexture(Texture* DTexture, Window* Window, Engine* Engine)
{
    const char Name[] = "DestroyTexture";
    const char Parameters[] = "(Texture* DTexture: 0x%p, Window* Window: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(DTexture)
        {
            if(!Window)
            {
                Error Error = {WARNING_INVALID_PARAMETER,"\0","Window is invalid.","\0","\0"};
                snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,DTexture,Window,Engine);
                snprintf(Error.Description,STRING_BUFFER_SIZE,"Window is NULL.");
                ThrowWarning(&Error,Engine);
                return;
            }
            if(!Window->Renderer)
            {
                Error Error = {WARNING_INVALID_PARAMETER,"\0","Window renderer is invalid.","\0","\0"};
                snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,DTexture,Window,Engine);
                snprintf(Error.Description,STRING_BUFFER_SIZE,"Renderer is NULL.");
                ThrowWarning(&Error,Engine);
                return;
            }
            DestroyObject(&Window->Textures,&Window->TextureReferences,(void*)DTexture,Engine);
            return;
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Invalid texture.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,DTexture,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"DTexture is NULL.");
        ThrowWarning(&Error,Engine);
    }
}

void DestroySprite(Sprite* DSprite, Window* Window, Engine* Engine)
{
    const char Name[] = "DestroySprite";
    const char Parameters[] = "(Sprite* DSprite: 0x%p, Window* Window: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(DSprite)
        {   
            if(!Window)
            {
                Error Error = {WARNING_INVALID_PARAMETER,"\0","Window is invalid.","\0","\0"};
                snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,DSprite,Window,Engine);
                snprintf(Error.Description,STRING_BUFFER_SIZE,"Window is NULL.");
                ThrowWarning(&Error,Engine);
                return;
            }
            if(!Window->Renderer)
            {
                Error Error = {WARNING_INVALID_PARAMETER,"\0","Window renderer is invalid.","\0","\0"};
                snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,DSprite,Window,Engine);
                snprintf(Error.Description,STRING_BUFFER_SIZE,"Renderer is NULL.");
                ThrowWarning(&Error,Engine);
                return;
            }
            DestroyObject(&Window->Sprites,&Window->SpriteReferences,(void*)DSprite,Engine);
            return;
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Invalid sprite.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,DSprite,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"DSprite is NULL.");
        ThrowWarning(&Error,Engine);
    }
}

void DestroyActor(Actor* DActor, Engine* Engine)
{
    const char Name[] = "DestroyActor";
    const char Parameters[] = "(Actor* DActor: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(DActor)
        {   
            DestroyObject(&Engine->Actors,&Engine->ActorReferences,(void*)DActor,Engine);
            return;
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Invalid actor.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,DActor,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"DActor is NULL.");
        ThrowWarning(&Error,Engine);
    }
}

void DestroyTimer(Timer* DTimer, Engine* Engine)
{
    const char Name[] = "DestroyTimer";
    const char Parameters[] = "(Timer* DTimer: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(DTimer)
        {   
            DestroyObject(&Engine->Clock.Timers,&Engine->Clock.TimerReferences,(void*)DTimer,Engine);
            return;
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Invalid timer.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,DTimer,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"DTimer is NULL.");
        ThrowWarning(&Error,Engine);
    }
}

void DestroyGamepad(Gamepad* DGamepad, Engine* Engine)
{
    const char Name[] = "DestroyGamepad";
    const char Parameters[] = "(Gamepad* DGamepad: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(DGamepad)
        {   
            DestroyObject(&Engine->Input.Gamepads,&Engine->Input.GamepadReferences,(void*)DGamepad,Engine);
            return;
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Invalid gamepad.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,DGamepad,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"DGamepad is NULL.");
        ThrowWarning(&Error,Engine);
    }
}

//find =================================================================================================================================================================================================================
handle GetObjectByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Pool* Objects)
{
    size_t SOR = Objects->ElementSize;
    uint32 ARM = Objects->AllocatedElements;
    bytepointer BP = (bytepointer)Objects->BasePointer;
    for(uint32 i = 0; i < ARM; i++)
    {
        size_t Offset = i * SOR;
        Object* O = (Object*)(BP+Offset);
        if(O->IsUsed)
        {
            void* Member = ((bytepointer)(O))+MemberOffset;
            if(!memcmp(Member,MemberValue,MemberSize))
            {
                return(O->ReferenceIndex);
            }
        }
    }
    return(SENTINEL_HANDLE);
}

handle GetSoundByName(char* Name, Engine* Engine)
{
    if(Engine)
    {
        char RealName[OBJECT_NAME_SIZE] = "\0";
        memcpy(RealName,Name,strlen(Name));
        return(GetObjectByProperty(RealName,offsetof(struct Sound,Name),OBJECT_NAME_SIZE,&Engine->Audio.Sounds));
    }
    return(SENTINEL_HANDLE);
}

handle GetSoundByID(id ID, Engine* Engine)
{
    if(Engine)
    {
        return(GetObjectByProperty(&ID,offsetof(struct Sound,ID),sizeof(id),&Engine->Audio.Sounds));
    }
    return(SENTINEL_HANDLE);
}

handle GetSoundByFile(char* File, Engine* Engine)
{
    if(Engine)
    {
        char RealFile[STRING_BUFFER_SIZE] = "\0";
        memcpy(RealFile,File,STRING_BUFFER_SIZE);
        return(GetObjectByProperty(RealFile,offsetof(struct Sound,File),STRING_BUFFER_SIZE,&Engine->Audio.Sounds));
    }
    return(SENTINEL_HANDLE);
}

handle GetMusicByName(char* Name, Engine* Engine)
{
    if(Engine)
    {
        char RealName[OBJECT_NAME_SIZE] = "\0";
        memcpy(RealName,Name,strlen(Name));
        return(GetObjectByProperty(RealName,offsetof(struct Music,Name),OBJECT_NAME_SIZE,&Engine->Audio.Musics));
    }
    return(SENTINEL_HANDLE);
}

handle GetMusicByID(id ID, Engine* Engine)
{
    if(Engine)
    {
        return(GetObjectByProperty(&ID,offsetof(struct Music,ID),sizeof(id),&Engine->Audio.Musics));
    }
    return(SENTINEL_HANDLE);
}

handle GetMusicByFile(char* File, Engine* Engine)
{
    if(Engine)
    {
        char RealFile[STRING_BUFFER_SIZE] = "\0";
        memcpy(RealFile,File,STRING_BUFFER_SIZE);
        return(GetObjectByProperty(RealFile,offsetof(struct Sound,File),STRING_BUFFER_SIZE,&Engine->Audio.Musics));
    }
    return(SENTINEL_HANDLE);
}

handle GetTextureByName(char* OName, Window* Window, Engine* Engine)
{
    const char Name[] = "GetTextureByName";
    const char Parameters[] = "char* OName: \"%s\", Window* Window: 0x%p, Engine* Engine: 0x%p";
    if(Engine)
    {
        if(Window && Window->IsUsed)
        {
            char RealName[OBJECT_NAME_SIZE] = "\0";
            memcpy(RealName,OName,strlen(OName));
            return(GetObjectByProperty(RealName,offsetof(struct Texture,Name),OBJECT_NAME_SIZE,&Window->Textures));
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Window pools are invalid.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,OName,Window,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"Textures, TextureReferences, Sprites, or SpriteReferences are NULL.");
        ThrowWarning(&Error,Engine);
    }
    return(SENTINEL_HANDLE);
}

handle GetTextureByID(id ID, Window* Window, Engine* Engine)
{
    const char Name[] = "GetTextureByID";
    const char Parameters[] = "id ID: %llu, Window* Window: 0x%p, Engine* Engine: 0x%p";
    if(Engine)
    {
        if(Window && Window->IsUsed)
        {
            return(GetObjectByProperty(&ID,offsetof(struct Texture,ID),sizeof(id),&Window->Textures));
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Window pools are invalid.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,ID,Window,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"Textures, TextureReferences, Sprites, or SpriteReferences are NULL.");
        ThrowWarning(&Error,Engine);
    }
    return(SENTINEL_HANDLE);
}

handle GetTextureByFile(char* File, Window* Window, Engine* Engine)
{
    const char Name[] = "GetTextureByFile";
    const char Parameters[] = "char* File: \"%s\", Winodw* Window: 0x%p, Engine* Engine: 0x%p";
    if(Engine)
    {
        if(Window && Window->IsUsed)
        {
            char RealFile[STRING_BUFFER_SIZE] = "\0";
            memcpy(RealFile,File,strlen(File));
            return(GetObjectByProperty(RealFile,offsetof(struct Texture,File),STRING_BUFFER_SIZE,&Window->Textures));
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Window pools are invalid.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,File,Window,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"Textures, TextureReferences, Sprites, or SpriteReferences are NULL.");
        ThrowWarning(&Error,Engine);
    }
    return(SENTINEL_HANDLE);
}

handle GetSpriteByName(char* OName, Window* Window, Engine* Engine)
{
    const char Name[] = "GetSpriteByName";
    const char Parameters[] = "char* OName: \"%s\", Window* Window: 0x%p Engine* Engine: 0x%p";
    if(Engine)
    {
        if(Window && Window->IsUsed)
        {
            char RealName[OBJECT_NAME_SIZE] = "\0";
            memcpy(RealName,OName,strlen(OName));
            return(GetObjectByProperty(RealName,offsetof(struct Sprite,Name),OBJECT_NAME_SIZE,&Window->Sprites));
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Window pools are invalid.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,OName,Window,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"Textures, TextureReferences, Sprites, or SpriteReferences are NULL.");
        ThrowWarning(&Error,Engine);
    }
    return(SENTINEL_HANDLE);
}

handle GetSpriteByID(id ID, Window* Window, Engine* Engine)
{
    const char Name[] = "GetSpriteByID";
    const char Parameters[] = "id ID: %llu, Window* Window: 0x%p, Engine* Engine: 0x%p";
    if(Engine)
    {
        if(Window && Window->IsUsed)
        {
            return(GetObjectByProperty(&ID,offsetof(struct Sprite,ID),sizeof(id),&Window->Sprites));
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Window pools are invalid.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,ID,Window,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"Textures, TextureReferences, Sprites, or SpriteReferences are NULL.");
        ThrowWarning(&Error,Engine);
    }
    return(SENTINEL_HANDLE);
}

handle GetSpriteByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Window* Window, Engine* Engine)
{
    const char Name[] = "GetSpriteByProperty";
    const char Parameters[] = "void* MemberValue: 0x%p, size_t MemberOffset: %llu, size_t MemberSize: %llu, Window* Window: 0x%p, Engine* Engine: 0x%p";
    if(Engine)
    {
        if(Window && Window->IsUsed)
        {
            return(GetObjectByProperty(MemberValue,MemberOffset,MemberSize,&Window->Sprites));
        }
        Error Error = {WARNING_INVALID_PARAMETER,"\0","Window pools are invalid.","\0","\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,MemberValue,MemberOffset,MemberSize,Window,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"Textures, TextureReferences, Sprites, or SpriteReferences are NULL.");
        ThrowWarning(&Error,Engine);
    }
    return(SENTINEL_HANDLE);
}

handle GetActorByName(char* Name, Engine* Engine)
{
    if(Engine)
    {
        char RealName[OBJECT_NAME_SIZE] = "\0";
        memcpy(RealName,Name,strlen(Name));
        return(GetObjectByProperty(RealName,offsetof(struct Actor,Name),OBJECT_NAME_SIZE,&Engine->Actors));
    }
    return(SENTINEL_HANDLE);
}

handle GetActorByID(id ID, Engine* Engine)
{
    if(Engine)
    {
        return(GetObjectByProperty(&ID,offsetof(struct Actor,ID),sizeof(id),&Engine->Actors));
    }
    return(SENTINEL_HANDLE);
}

handle GetActorByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Engine* Engine)
{
    if(Engine)
    {
        return(GetObjectByProperty(MemberValue,MemberOffset,MemberSize,&Engine->Actors));
    }
    return(SENTINEL_HANDLE);
}

handle GetTimerByName(char* Name, Engine* Engine)
{
    if(Engine)
    {
        char RealName[OBJECT_NAME_SIZE] = "\0";
        memcpy(RealName,Name,strlen(Name));
        return(GetObjectByProperty(RealName,offsetof(struct Timer,Name),OBJECT_NAME_SIZE,&Engine->Clock.Timers));
    }
    return(SENTINEL_HANDLE);
}

handle GetTimerByID(id ID, Engine* Engine)
{
    if(Engine)
    {
        return(GetObjectByProperty(&ID,offsetof(struct Timer,ID),sizeof(id),&Engine->Clock.Timers));
    }
    return(SENTINEL_HANDLE);
}

handle GetTimerByProperty(void* MemberValue, size_t MemberOffset, size_t MemberSize, Engine* Engine)
{
    if(Engine)
    {
        return(GetObjectByProperty(MemberValue,MemberOffset,MemberSize,&Engine->Clock.Timers));
    }
    return(SENTINEL_HANDLE);
}
