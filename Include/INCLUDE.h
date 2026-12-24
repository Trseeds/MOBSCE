#ifndef INCLUDE_H
#define INCLUDE_H

#include <SDL.h>
#if SDL_VERSION_MAJOR != 2
    #error "SDL 2 is required! Version 2.26.0 or greater is required."
#endif
#if SDL_VERSION_MINOR < 26
    #error "SDL 2 version 2.26.0 or greater is required!"
#endif
#include <SDL_mixer.h>
#if SDL_MIXER_MAJOR_VERSION != 2
    #error "SDL2_mixer is required!"
#endif
#include <SDL_image.h>
#if SDL_IMAGE_MAJOR_VERSION != 2
    #error "SDL2_image is required!"
#endif

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#endif