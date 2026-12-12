#include "MOBSCE.h"

handle CreateMWindow(char* WindowTitle, char* WindowIconPath, Vector2 Dimensions, Vector2 Position, uint16 WindowFlags, uint16 RendererFlags, Engine* Engine)
{
    const char Name[] = "CreateMWindow";
    const char Parameters[] = "char* WindowTitle: \"%s\", char* WindowIconPath: \"%s\", Vector2 Dimensions: 0x%p, Vector2 Position: 0x%p, uint16 WindowFlags: %d, uint16 RendererFlags: %d, Engine* Engine: 0x%p";
    if(Engine)
    {
        Window* NW = CreateObject(&Engine->Video.Windows,&Engine->Video.WindowReferences,Engine);
        if(!NW)
        {
            Error Error = {WARNING_INVALID_PARAMETER,"\0","Failed to create window object.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,WindowTitle,WindowIconPath,&Dimensions,&Position,WindowFlags,RendererFlags,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"CreateObject failed and returned 0x%p",NW);
            ThrowWarning(&Error,Engine);
            return(SENTINEL_HANDLE);
        }
        NW->Window = SDL_CreateWindow(WindowTitle,Position.X,Position.Y,Dimensions.X,Dimensions.Y,WindowFlags);
        if(!NW->Window)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Failed to create window.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,WindowTitle,WindowIconPath,&Dimensions,&Position,WindowFlags,RendererFlags,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL_CreateWindow failed and returned 0x%p",NW->Window);
            ThrowWarning(&Error,Engine);
            DestroyMWindow(NW,Engine);
            return(SENTINEL_HANDLE);
        }
        //REPLACE -1 WITH DRIVER LISTING SYSTEM!
        NW->Renderer = SDL_CreateRenderer(NW->Window,-1,RendererFlags);
        if(!NW->Renderer)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Failed to create renderer.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,WindowTitle,WindowIconPath,&Dimensions,&Position,WindowFlags,RendererFlags,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL_CreateRenderer failed and returned 0x%p",NW->Renderer);
            ThrowWarning(&Error,Engine);
            DestroyMWindow(NW,Engine);
            return(SENTINEL_HANDLE);
        }

        SDL_Surface* Icon = IMG_Load(WindowIconPath);
        if(!Icon)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Failed to create icon.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,WindowTitle,WindowIconPath,&Dimensions,&Position,WindowFlags,RendererFlags,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"IMG_Load failed and returned 0x%p",Icon);
            ThrowWarning(&Error,Engine);
        }
        else
        {
            SDL_SetWindowIcon(NW->Window,Icon);
        }
        SDL_FreeSurface(Icon);
        //REPLACE NEAREST WITH CONFIGURATION!!
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"nearest");

        SDL_GetRendererOutputSize(NW->Renderer,&NW->RendererDimensions.X,&NW->RendererDimensions.Y);
        NW->EventID = SDL_GetWindowID(NW->Window);
        NW->Sprites.AllocationThreshold = 1000;
        NW->Sprites.ElementSize = sizeof(struct Sprite);
        NW->Sprites.FreeFunction = NULL;
        NW->SpriteReferences.AllocationThreshold = 10000;
        NW->SpriteReferences.ElementSize = sizeof(struct Sprite*);
        NW->SpriteReferences.PointerElements = true;
        NW->Textures.AllocationThreshold = 10;
        NW->Textures.ElementSize = sizeof(struct Texture);
        NW->Textures.FreeFunction = &TextureFreeFunction;
        NW->TextureReferences.AllocationThreshold = 100;
        NW->TextureReferences.ElementSize = sizeof(struct Texture*);
        NW->TextureReferences.PointerElements = true;
        strncpy(NW->Name,WindowTitle,OBJECT_NAME_SIZE);
        NW->Name[OBJECT_NAME_SIZE-1] = '\0';
        strncpy(NW->WindowIconPath,WindowIconPath,STRING_BUFFER_SIZE);
        NW->WindowIconPath[STRING_BUFFER_SIZE-1] = '\0';
        InitPool(&NW->Sprites,Engine);
        InitPool(&NW->SpriteReferences,Engine);
        InitPool(&NW->Textures,Engine);
        InitPool(&NW->TextureReferences,Engine);
        return(NW->ReferenceIndex);
    }
    return(ERROR_INVALID_ENGINE);
}

void DestroyMWindow(Window* Window, Engine* Engine)
{
    if(Engine)
    {
        if(Window->IsUsed)
        {
            for(sysuint i = 0; i < Window->Sprites.AllocatedElements; i++)
            {
                Sprite* S = &((Sprite*)Window->Sprites.BasePointer)[i];
                if(S->IsUsed)
                {
                    DestroySprite(S,Window,Engine);
                }
            }
            for(sysuint i = 0; i < Window->Textures.AllocatedElements; i++)
            {
                Texture* T = &((Texture*)Window->Textures.BasePointer)[i];
                if(T->IsUsed)
                {
                    DestroyTexture(T,Window,Engine);
                }
            }
            CleanupPool(&Window->Sprites,Engine);
            CleanupPool(&Window->SpriteReferences,Engine);
            CleanupPool(&Window->Textures,Engine);
            CleanupPool(&Window->TextureReferences,Engine);
            DestroyObject(&Engine->Video.Windows,&Engine->Video.WindowReferences,(Object*)Window,Engine);
        }
    }
}

int8 DrawSprite(Sprite* Sprite, Engine* Engine)
{
    const char Name[] = "DrawSprite";
    const char Parameters[] = "(Sprite* Sprite: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(!Sprite)
        {
            Error Error = {WARNING_INVALID_PARAMETER,"\0","Invalid sprite.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Sprite,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"Sprite is NULL.");
            ThrowWarning(&Error,Engine);
            return(WARNING_INVALID_PARAMETER);
        }

        if(Sprite->TextureReference == SENTINEL_HANDLE || Sprite->TextureID == SENTINEL_ID)
        {
            //error
        }
        if(Sprite->WindowReference == SENTINEL_HANDLE || Sprite->WindowID == SENTINEL_ID)
        {
            //error
        }
        Window* SW = ((Window**)(Engine->Video.WindowReferences.BasePointer))[Sprite->WindowReference];
        if(SW->ID != Sprite->WindowID)
        {
            //error
        }
        Texture* ST = ((Texture**)(SW->TextureReferences.BasePointer))[Sprite->TextureReference];
        if(ST->ID != Sprite->TextureID)
        {
            //error
        }
        SDL_Renderer* SR = SW->Renderer;
        if(!SR)
        {
            //error
        }

        SpriteRenderParameters* RP = &Sprite->RenderParameters;
        SDL_Texture* SDLT;
        if(ST->IsPaletted)
        {
            if(RP->PaletteIndex >= ST->NumberOfPalettes)
            {
                Error Error = {WARNING_INVALID_PARAMETER,"\0","Invalid palette.","\0","\0"};
                snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Sprite,Engine);
                snprintf(Error.Description,STRING_BUFFER_SIZE,"Palette %d is out of bounds.",RP->PaletteIndex);
                ThrowWarning(&Error,Engine);
                SDLT = ST->Texture;
                RP->Texture = ST->Texture;
            }
            else
            {
                SDLT = ST->TextureVariants[RP->PaletteIndex];
                RP->Texture = ST->TextureVariants[RP->PaletteIndex];
            }
        }
        else
        {
            SDLT = ST->Texture;
            RP->Texture = ST->Texture;
        }

        SDL_Rect Source;
        SDL_Rect Destination;
        Source.x = RP->Origin.X;
        Source.y = RP->Origin.Y;
        Source.w = RP->Origin.Z;
        Source.h = RP->Origin.W;
        Destination.x = RP->Position.X;
        Destination.y = RP->Position.Y;
        Destination.w = RP->Dimensions.X;
        Destination.h = RP->Dimensions.Y;
        
        int ResultA = SDL_SetTextureAlphaMod(SDLT,RP->Transparency);
        int ResultC = SDL_SetTextureColorMod(SDLT,RP->Tint.R,RP->Tint.G,RP->Tint.B);

        int ResultR = SDL_RenderCopyEx(
            SR,SDLT,
            &Source,
            &Destination,
            RP->Angle,
            NULL,
            RP->Flip);
        if(ResultR != 0)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Could not draw sprite.","\0","\0"};
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Sprite,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL_RenderCopyEX failed and returned %d.",ResultR);
            ThrowWarning(&Error,Engine);
            return(WARNING_SDL_FAILURE);
        }
        if(ResultA != 0 || ResultC != 0)
        {
            Error Error = {WARNING_SDL_FAILURE,"\0","Special sprite effects failed to render.","\0","\0"};
            snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
            snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Sprite,Engine);
            snprintf(Error.Description,STRING_BUFFER_SIZE,"SDL_SetTextureAlphaMod returned %d and SDL_SetTextureColorMod returned %d.",ResultA,ResultC);
            ThrowWarning(&Error,Engine);
            return(WARNING_SDL_FAILURE);
        }
        return(RETURN_SUCCESS);
    }
    return(ERROR_INVALID_ENGINE);
}

int8 RenderMWindow(Window* Window, Engine* Engine)
{
    const char Name[] = "RenderMWindow";
    const char Parameters[] = "(Window* Window: 0x%p, Engine* Engine: 0x%p)";
    if(Engine)
    {
        if(Engine->Video.Render)
        {
            if(!Window)
            {
                Error Error = {WARNING_INVALID_PARAMETER,"\0","Invalid window.","\0","\0"};
                snprintf(Error.Thrower,STRING_BUFFER_SIZE,"%s",Name);
                snprintf(Error.Parameters,STRING_BUFFER_SIZE,Parameters,Window,Engine);
                snprintf(Error.Description,STRING_BUFFER_SIZE,"Window is NULL.");
                ThrowWarning(&Error,Engine);
                return(WARNING_INVALID_PARAMETER);
            }
            if(Window->FixedRendererDimensions == false)
            {
                int* w = &Window->Dimensions.X;
                int* h = &Window->Dimensions.Y;
                SDL_GetWindowSizeInPixels(Window->Window,w,h);
                SDL_RenderSetLogicalSize(Window->Renderer,*w,*h);
                Window->RendererDimensions.X = Window->Dimensions.X;
                Window->RendererDimensions.Y = Window->Dimensions.Y;
            }
            uint32 WF = SDL_GetWindowFlags(Window->Window);
            Window->IsFocused = (WF & SDL_WINDOW_INPUT_FOCUS);
            Sprite* S = Window->Sprites.BasePointer;
            sysuint ASM = Window->Sprites.AllocatedElements;
            Sprite** SR = Window->SpriteReferences.BasePointer;
            if(Engine->SpriteZResortNeeded)
            {
                qsort(S, ASM, sizeof(struct Sprite), QSSortSpritesByZ);
                Engine->SpriteZResortNeeded = false;
            }

            for(sysuint i = 0; i < ASM; i++)
            {
                if(S[i].IsUsed)
                {
                    SR[S[i].ReferenceIndex] = &S[i];
                    if(S[i].RenderParameters.Visible)
                    {
                        DrawSprite(&S[i],Engine);
                    }
                }
            }

            SDL_RenderPresent(Window->Renderer);
        }
        return(RETURN_SUCCESS);
    }
    return(ERROR_INVALID_ENGINE);
}

void ResizeRenderer(Window* Window, int W, int H)
{
    if(Window)
    {
        if(Window->Renderer)
        {
            SDL_RenderSetLogicalSize(Window->Renderer,W,H);
        }
    }
}

void ResizeMWindow(Window* Window, int W, int H)
{
    if(Window)
    {
        if(Window->Window)
        {
            SDL_SetWindowSize(Window->Window,W,H);
        }
    }
}

void MoveMWindow(Window* Window, int X, int Y)
{
    if(Window)
    {
        if(Window->Window)
        {
            SDL_SetWindowPosition(Window->Window,X,Y);
        }
    }
}