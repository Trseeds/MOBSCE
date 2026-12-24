#ifndef AUDIO_H
#define AUDIO_H

#include "TYPES.h"

typedef struct Audio {
	Pool Sounds;
	Pool SoundReferences;
	Pool Musics;
	Pool MusicReferences;
	uint32 Samplerate; //The sample rate in Hz.
	uint16 Channels; //Sound channels. 1 for mono, 2 for stereo, etc.
	uint16 Chunksize; //Amount of data sent at a time. Smaller chunks are less latent but more expensive.
	uint32 Voices; //Amount of mixing channels. No relation to channels.
	uint8 MusicVolume; //0 - 100
	uint8 SoundVolume; //0 - 100
	uint32 Codecs; //MIX_Init flags.
	bool Muted; //If set, sounds will not play and music will play with a volume of 0.
	bool Audiate; //If not set, Audio will not be initialized.
} Audio;

//Internal
//Initializes audio.
int8 InitAudio(Engine* Engine);

//Public
//Returns a panning value. X is treated as a point within Window's logical dimensions. If X is closer to the left side then the value returned will pan left. EdgeDistance extends how far to one side X can be before hardpanning.
uint8 ScreenPan(int32 X, uint32 EdgeDistance, Window* Window, Engine* Engine);

//Public
//Returns a volume value. X is treated as a point within Window's logical dimensions. If X is far from the center then the value will be quiet. EdgeDistance extends how far to one side X can be before muting.
uint8 ScreenVolume(int32 X, uint32 EdgeDistance, Window* Window, Engine* Engine);

//Public
//Plays Sound on channel Voice with volume Volume and panning Pan.
int8 PlaySound(Mix_Chunk* Sound, int32 Voice, uint8 Volume, uint8 Pan, Engine* Engine);

//Internal
//Sets the volume of music to the volume in Engine.Audio.MusicVolume.
int8 MixMusicVolume(Engine* Engine);

//Public
//Plays Music Loops times. Loops == -1 will cause the music to loop forever.
int8 PlayMusic(Mix_Music* Music, int8 Loops, Engine* Engine);

#endif