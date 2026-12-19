cd ..
make -j
gcc -std=c11 -O2 -g3 ^
  -IDependencies/SDL2/Include -IDependencies/SDL2_image/Include -IDependencies/SDL2_mixer/Include -IInclude -IDemo ^
  Demo/GAME.c -o Demo/Game.exe ^
  -LBinaries ^
  -L"Dependencies/SDL2/Binaries" ^
  -L"Dependencies/SDL2_image/Binaries" ^
  -L"Dependencies/SDL2_mixer/Binaries" ^
  -lMOBSCE -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_mixer -lm
make clean
cd Demo
Game.exe