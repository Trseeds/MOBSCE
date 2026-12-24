#include "MOBSCE.h"

void ThrowError(Error* Error, Engine* Engine)
{
    char BoxErrorMessage[STRING_BUFFER_SIZE];
    uint8 EL = Engine->ERROR_LEVEL;
    if(EL != ERROR_DISABLE)
    {
        if(EL == ERROR_SHOW)
        {
            snprintf(BoxErrorMessage,STRING_BUFFER_SIZE,"An error has occurred.");
        }
        if(EL == ERROR_SHOW_MESSAGE)
        {
            snprintf(BoxErrorMessage,STRING_BUFFER_SIZE,"Error Message: %s",Error->Message);
        }
        if(EL == ERROR_SHOW_ALL)
        {
            snprintf(BoxErrorMessage,STRING_BUFFER_SIZE,"Error Message: %s\nThrower: %s%s\nDescription: %s",Error->Message,Error->Thrower,Error->Parameters,Error->Description);
        }
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Fatal Error!",BoxErrorMessage,NULL);
    }
    CleanupEngine(Engine);
}

void ThrowWarning(Error* Warning, Engine* Engine)
{
    uint8 WL = Engine->WARNING_LEVEL;
    if(WL > WARNING_DISABLE)
    {
        if(WL == WARNING_SHOW_MESSAGE)
        {
            printf("\n\nWarning: %s\n\n",Warning->Message);
        }
        if(WL == WARNING_SHOW_ALL)
        {
            printf("\n\nWarning: %s\nThrower: %s%s\nDescription: %s\n\n",Warning->Message,Warning->Thrower,Warning->Parameters,Warning->Description);
        }
    }
}

id GetNewObjectID(Engine* Engine)
{
    const char Name[] = "GetNewObjectID";
    const char Parameters[] = "(Engine* Engine: 0x%p)";
    if(Engine->IDCounter == (id)UNSIGNED_TYPE_MAX_VAL)
    {
        Error Error = {ERROR_ID_OVERFLOW,"\0","The ID counter has overflown!","\0", "\0"};
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"The ID counter has reached the maximum value that the id type can store. (%llu)",Engine->IDCounter);
        ThrowError(&Error,Engine);
    }
    return(++Engine->IDCounter);
}

int64 LinearMap(int64 Number, int64 DomainMin, int64 DomainMax, int64 RangeMin, int64 RangeMax)
{
    return(RangeMin + (Number - DomainMin) * (RangeMax - RangeMin) / (DomainMax - DomainMin));
}

void SeedRNG(Engine* Engine)
{
    srand(Engine->Clock.RealTimeMS);
}

int64 GetRandomNumber(int64 Min, int64 Max)
{
    return(LinearMap(rand(),0,RAND_MAX,Min,Max));
}

int8 InitSDL(Engine* Engine)
{
    const char Name[] = "InitSDL";
    const char Parameters[] = "(Engine* Engine: 0x%p)";

    SDL_version SDLV;
    SDL_GetVersion(&SDLV);
    if(SDLV.major != 2 || SDLV.minor < 26)
    {
        Error Error = {ERROR_SDL_FAILURE,"\0","Incorrect version of SDL!","\0", "\0"};
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL version 2.26.0 or greater is required! Current version is %d.%d.%d.",SDLV.major,SDLV.minor,SDLV.patch);
        ThrowError(&Error,Engine);
        return(ERROR_SDL_FAILURE);
    }
    int Result = SDL_Init(SDL_INIT_EVERYTHING);
    if(Result != 0)
    {
        Error Error = {ERROR_SDL_FAILURE,"\0","Failed to start SDL!","\0", "\0"};
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Engine);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL_Init failed and returned %d.",Result);
        ThrowError(&Error,Engine);
        return(ERROR_SDL_FAILURE);
    }

    if(Engine->Video.Render)
    {
        const SDL_version* IMGV = IMG_Linked_Version();
        if(IMGV->major != 2)
        {
            Error Error = {ERROR_SDL_FAILURE,"\0","Incorrect version of SDL_image!","\0", "\0"};
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL_image version 2.0.0 or greater is required! Current version is %d.%d.%d.",IMGV->major,IMGV->minor,IMGV->patch);
            ThrowError(&Error,Engine);
            return(ERROR_SDL_FAILURE);
        }
        Result = IMG_Init(Engine->Video.ImageFormats);
        if(Result != Engine->Video.ImageFormats)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Failed to start SDL IMG.","\0", "\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"IMG_Init failed and returned %d.",Result);
            ThrowWarning(&Error,Engine);
            return(WARNING_SDL_FAILURE);
        }
    }

    if(Engine->Audio.Audiate)
    {
        const SDL_version* MIXV = Mix_Linked_Version();
        if(MIXV->major != 2)
        {
            Error Error = {ERROR_SDL_FAILURE,"\0","Incorrect version of SDL_mixer!","\0", "\0"};
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL_mixer version 2.0.0 or greater is required! Current version is %d.%d.%d.",MIXV->major,MIXV->minor,MIXV->patch);
            ThrowError(&Error,Engine);
            return(ERROR_SDL_FAILURE);
        }
        Result = Mix_Init(Engine->Audio.Codecs);
        if(Result != Engine->Audio.Codecs || Result == 0)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Failed to start SDL Mixer.","\0", "\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"Mix_Init failed and returned %d.",Result);
            ThrowWarning(&Error,Engine);
            return(WARNING_SDL_FAILURE);
        }
    }

    return(RETURN_SUCCESS);
}

void CleanupSDL()
{
    IMG_Quit();
    Mix_Quit();
    SDL_Quit();
}

int8 GetSDLEvents(Engine* Engine)
{
    if(Engine)
    {
        SDL_Event* EE = Engine->Events;
        memset(EE,0,EVENT_QUEUE_SIZE*sizeof(SDL_Event));
        int i = 0;
        SDL_Event Event;
        while(SDL_PollEvent(&Event))
        {
            if(i < EVENT_QUEUE_SIZE)
            {
                EE[i] = Event;
                i++;
            }
        }
        return(RETURN_SUCCESS);
    }
    return(ERROR_INVALID_ENGINE);
}

int8 GetBasePath(Engine* Engine)
{
    const char Name[] = "GetBasePath";
    const char Parameters[] = "(Engine* Engine: 0x%p)";
    if(Engine)
    {
        char* Result = SDL_GetBasePath();
        if(!Result)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Failed to get base path!","\0", "\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL_GetbasePath failed and returned %d.",Result);
            ThrowError(&Error,Engine);
            return(ERROR_SDL_FAILURE);
        }
        char* EBP = Engine->BasePath;
        strncpy(EBP,Result,STRING_BUFFER_SIZE);

        for(int i = 0; i < STRING_BUFFER_SIZE; i++)
        {
            if(EBP[i] == '\\')
            {
                EBP[i] = '/';
            }
        }

        return(RETURN_SUCCESS);
    }
    return(ERROR_INVALID_ENGINE);
}

char* GetAssetPath(char* Asset, char* Output, Engine* Engine)
{
    if(Engine)
    {
        char Path[STRING_BUFFER_SIZE];
        snprintf(Path,STRING_BUFFER_SIZE,"%s%s",Engine->BasePath,Asset);
        strncpy(Output,Path,STRING_BUFFER_SIZE);
        return(Output);
    }
    return(NULL);
}

Engine* InitEngine(int8 ERROR_LEVEL, int8 WARNING_LEVEL, bool Render, bool Audiate)
{
    const char Name[] = "InitEngine";
    const char Parameters[] = "(int ERROR_LEVEL: %d, int WARNING_LEVEL: %d, bool Render: %d, bool Audiate: %d)";
    Engine* NewEngine = (Engine*)OSMemoryAllocate(sizeof(Engine));
    if(!NewEngine)
    {
        Error Error = {ERROR_MEMORY,"\0","Failed to allocate memory!","\0", "\0"};
        snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
        snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,ERROR_LEVEL,WARNING_LEVEL,Render,Audiate);
        snprintf(Error.Description,STRING_BUFFER_SIZE,"OSMemoryAllocate failed and returned: 0x%p",NewEngine);
        ThrowError(&Error,NewEngine);
        return(NULL);
    }

    NewEngine->ERROR_LEVEL = ERROR_LEVEL;
    NewEngine->WARNING_LEVEL = WARNING_LEVEL;
    NewEngine->Video.Render = Render;
    NewEngine->Audio.Audiate = Audiate;

    GetBasePath(NewEngine);
    InitSDL(NewEngine);

    if(NewEngine->Audio.Audiate)
    {
        InitAudio(NewEngine);
        NewEngine->Audio.Sounds.AllocationThreshold = 10;
        NewEngine->Audio.Sounds.ElementSize = sizeof(struct Sound);
        NewEngine->Audio.Sounds.FreeFunction = &SoundFreeFunction;
        NewEngine->Audio.SoundReferences.AllocationThreshold = 100;
        NewEngine->Audio.SoundReferences.ElementSize = sizeof(struct Sound*);
        NewEngine->Audio.SoundReferences.PointerElements = true;
        NewEngine->Audio.Musics.AllocationThreshold = 10;
        NewEngine->Audio.Musics.ElementSize = sizeof(struct Music);
        NewEngine->Audio.Musics.FreeFunction = &MusicFreeFunction;
        NewEngine->Audio.MusicReferences.AllocationThreshold = 100;
        NewEngine->Audio.MusicReferences.ElementSize = sizeof(struct Music*);
        NewEngine->Audio.MusicReferences.PointerElements = true;
        InitPool(&NewEngine->Audio.Sounds,NewEngine);
        InitPool(&NewEngine->Audio.SoundReferences,NewEngine);
        InitPool(&NewEngine->Audio.Musics,NewEngine);
        InitPool(&NewEngine->Audio.MusicReferences,NewEngine);
    }
    if(NewEngine->Video.Render)
    {
        NewEngine->Video.Windows.AllocationThreshold = 10;
        NewEngine->Video.Windows.ElementSize = sizeof(struct Window);
        NewEngine->Video.Windows.FreeFunction = &WindowFreeFunction;
        NewEngine->Video.WindowReferences.AllocationThreshold = 100;
        NewEngine->Video.WindowReferences.ElementSize = sizeof(struct Window*);
        NewEngine->Video.WindowReferences.PointerElements = true;
        InitPool(&NewEngine->Video.Windows,NewEngine);
        InitPool(&NewEngine->Video.WindowReferences,NewEngine);
    }

    NewEngine->Actors.AllocationThreshold = 1000;
    NewEngine->Actors.ElementSize = sizeof(struct Actor);
    NewEngine->Actors.FreeFunction = &ActorFreeFunction;
    NewEngine->ActorReferences.AllocationThreshold = 10000;
    NewEngine->ActorReferences.ElementSize = sizeof(struct Actor*);
    NewEngine->ActorReferences.PointerElements = true;
    NewEngine->Clock.Timers.AllocationThreshold = 1000;
    NewEngine->Clock.Timers.ElementSize = sizeof(struct Timer);
    NewEngine->Clock.Timers.FreeFunction = NULL;
    NewEngine->Clock.TimerReferences.AllocationThreshold = 10000;
    NewEngine->Clock.TimerReferences.ElementSize = sizeof(struct Timer*);
    NewEngine->Clock.TimerReferences.PointerElements = true;
    NewEngine->Input.Gamepads.AllocationThreshold = 10;
    NewEngine->Input.Gamepads.ElementSize = sizeof(struct Gamepad);
    NewEngine->Input.Gamepads.FreeFunction = &GamepadFreeFunction;
    NewEngine->Input.GamepadReferences.AllocationThreshold = 100;
    NewEngine->Input.GamepadReferences.ElementSize = sizeof(struct Gamepad*);
    NewEngine->Input.GamepadReferences.PointerElements = true;
    InitPool(&NewEngine->Actors,NewEngine);
    InitPool(&NewEngine->ActorReferences,NewEngine);
    InitPool(&NewEngine->Clock.Timers,NewEngine);
    InitPool(&NewEngine->Clock.TimerReferences,NewEngine);
    InitPool(&NewEngine->Input.Gamepads,NewEngine);
    InitPool(&NewEngine->Input.GamepadReferences,NewEngine);

    KeepTime(NewEngine);
    SeedRNG(NewEngine);
    NewEngine->Running = true;
    return(NewEngine);
}

void TickActors(Engine* Engine)
{
    for(sysuint i = 0; i < Engine->Actors.AllocatedElements; i++)
    {
        Actor* A = Engine->Actors.BasePointer;
        if(A[i].IsUsed)
        {
            if(((Actor)A[i]).Routine)
            {
                A[i].Routine(&A[i],Engine);
            }
        }
    }
}

int8 RunEngine(Engine* Engine)
{
    if(Engine)
    {
        GetSDLEvents(Engine);
        GetInput(Engine);
        TickActors(Engine);
        KeepTime(Engine);
        //SeedRNG(Engine);
        TickTimers(Engine);
        MixMusicVolume(Engine);
        return(RETURN_SUCCESS);
    }
    return(ERROR_INVALID_ENGINE);
}

int8 CleanupEngine(Engine* Engine)
{
    if(Engine)
    {
        if(Engine->Audio.Audiate)
        {
            CleanupPool(&Engine->Audio.Sounds,Engine);
            CleanupPool(&Engine->Audio.SoundReferences,Engine);
            CleanupPool(&Engine->Audio.Musics,Engine);
            CleanupPool(&Engine->Audio.MusicReferences,Engine);
        }
        if(Engine->Video.Render)
        {
            for(sysuint i = 0; i < Engine->Video.Windows.AllocatedElements; i++)
            {
                Window* W = &((Window*)(Engine->Video.Windows.BasePointer))[i];
                if(W->IsUsed)
                {
                    DestroyMWindow(W,Engine);
                }
            }
        }
        CleanupPool(&Engine->Video.Windows,Engine);
        CleanupPool(&Engine->Video.WindowReferences,Engine);
        CleanupPool(&Engine->Actors,Engine);
        CleanupPool(&Engine->ActorReferences,Engine);
        CleanupPool(&Engine->Clock.Timers,Engine);
        CleanupPool(&Engine->Clock.TimerReferences,Engine);
        CleanupPool(&Engine->Input.Gamepads,Engine);
        CleanupPool(&Engine->Input.GamepadReferences,Engine);
        
        memset(Engine,0,sizeof(struct Engine));
        OSMemoryFree(Engine,sizeof(struct Engine));
        return(RETURN_SUCCESS);
    }
    return(ERROR_INVALID_ENGINE);
}