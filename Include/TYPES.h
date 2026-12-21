#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <stdbool.h>

typedef unsigned char* bytepointer; //use for raw byte logic
typedef unsigned char ubyte;
typedef signed char sbyte;
typedef uint8_t uint8;
typedef int8_t int8;
typedef uint16_t uint16;
typedef int16_t int16;
typedef uint32_t uint32;
typedef int32_t int32;
typedef uint64_t uint64;
typedef int64_t int64;
typedef size_t sysuint;
typedef sysuint handle;
typedef sysuint id;
#define UNSIGNED_TYPE_MAX_VAL (0-1)

typedef struct NVector2 {
	sysuint X;
	sysuint Y;
} NVector2;

typedef struct NVector3 {
	sysuint X;
	sysuint Y;
	sysuint Z;
} NVector3;

typedef struct NVector4 {
	sysuint X;
	sysuint Y;
	sysuint Z;
	sysuint W;
} NVector4;

typedef struct BVector2 {
	ubyte X;
	ubyte Y;
} BVector2;

typedef struct BVector3 {
	ubyte X;
	ubyte Y;
	ubyte Z;
} BVector3;

typedef struct BVector4 {
	ubyte X;
	ubyte Y;
	ubyte Z;
	ubyte W;
} BVector4;

typedef struct Vector2 {
	int32 X;
	int32 Y;
} Vector2;

typedef struct Vector3 {
	int32 X;
	int32 Y;
	int32 Z;
} Vector3;

typedef struct Vector4 {
	int32 X;
	int32 Y;
	int32 Z;
	int32 W;
} Vector4;

typedef struct FVector2 {
	float X;
	float Y;
} FVector2;

typedef struct FVector3 {
	float X;
	float Y;
	float Z;
} FVector3;

typedef struct FVector4 {
	float X;
	float Y;
	float Z;
	float W;
} FVector4;

typedef struct DVector2 {
	double X;
	double Y;
} DVector2;

typedef struct DVector3 {
	double X;
	double Y;
	double Z;
} DVector3;

typedef struct DVector4 {
	double X;
	double Y;
	double Z;
	double W;
} DVector4;

typedef struct Color {
	uint8 R;
	uint8 G;
	uint8 B;
	uint8 A;
} Color;

#define MAX_PAL_COLORS (uint8)UNSIGNED_TYPE_MAX_VAL
typedef struct Palette {
	uint8 NumberOfColors;
	Color Colors[MAX_PAL_COLORS]; //happy now?
} Palette;

#endif