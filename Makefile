Compiler = gcc
Archiver = ar

DependencyDir = Dependencies
SDL2 ?= $(DependencyDir)/SDL2
SDL2_image ?= $(DependencyDir)/SDL2_image
SDL2_mixer ?= $(DependencyDir)/SDL2_mixer

IncludeFlags = 	-I$(SDL2)/Include \
               	-I$(SDL2_image)/Include \
               	-I$(SDL2_mixer)/Include \
				-I Include
CompilerFlags = -g3 -O2 -std=c11

Sources := $(wildcard Source/*.c)
Objects := $(patsubst Source/%.c,Binaries/%.o,$(Sources))

LibPath = Binaries/libMOBSCE.a

ifeq ($(OS),Windows_NT)
    makebin = if not exist Binaries mkdir Binaries
else
    makebin = mkdir -p Binaries
endif

ifeq ($(OS),Windows_NT)
	delbin = rmdir /s /q Binaries
else
	delbin = rm -rf Binaries
endif

all: $(LibPath)

$(LibPath): $(Objects)
	$(Archiver) rcs $@ $^

Binaries/%.o: Source/%.c
	$(makebin)
	$(Compiler) $(IncludeFlags) $(CompilerFlags) -c $< -o $@

clean:
	$(delbin)