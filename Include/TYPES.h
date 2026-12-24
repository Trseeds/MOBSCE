#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <stdbool.h>

typedef unsigned char* bytepointer; //Use for byte logic on void pointers.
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
typedef size_t sysuint; //System word size.
typedef sysuint handle; //Use for object access.
typedef sysuint id; //Globally unique object identifier.
#define UNSIGNED_TYPE_MAX_VAL (0-1) //When casted to an unsigned type this value underflows to 0xF...F.

/*
Vectors are general data containers with N members of X size.
WVectorN - System word size.
BVectorN - ubyte.
uiXVectorN - Unsigned integer X.
iXVectorN - Signed integer X.
VectorN - Signed 32-bit integer.
FVectorN - float.
DVectorN - double.
*/

typedef struct WVector2 {
	sysuint X;
	sysuint Y;
} WVector2;
typedef struct WVector3 {
	sysuint X;
	sysuint Y;
	sysuint Z;
} WVector3;
typedef struct WVector4 {
	sysuint X;
	sysuint Y;
	sysuint Z;
	sysuint W;
} WVector4;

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

typedef struct ui8Vector2 {
	uint8 X;
	uint8 Y;
} ui8Vector2;
typedef struct ui8Vector3 {
	uint8 X;
	uint8 Y;
	uint8 Z;
} ui8Vector3;
typedef struct ui8Vector4 {
	uint8 X;
	uint8 Y;
	uint8 Z;
	uint8 W;
} ui8Vector4;

typedef struct i8Vector2 {
	int8 X;
	int8 Y;
} i8Vector2;
typedef struct i8Vector3 {
	int8 X;
	int8 Y;
	int8 Z;
} i8Vector3;
typedef struct i8Vector4 {
	int8 X;
	int8 Y;
	int8 Z;
	int8 W;
} i8Vector4;

typedef struct ui16Vector2 {
	uint16 X;
	uint16 Y;
} ui16Vector2;
typedef struct ui16Vector3 {
	uint16 X;
	uint16 Y;
	uint16 Z;
} ui16Vector3;
typedef struct ui16Vector4 {
	uint16 X;
	uint16 Y;
	uint16 Z;
	uint16 W;
} ui16Vector4;

typedef struct i16Vector2 {
	int16 X;
	int16 Y;
} i16Vector2;
typedef struct i16Vector3 {
	int16 X;
	int16 Y;
	int16 Z;
} i16Vector3;
typedef struct i16Vector4 {
	int16 X;
	int16 Y;
	int16 Z;
	int16 W;
} i16Vector4;

typedef struct ui32Vector2 {
	uint32 X;
	uint32 Y;
} ui32Vector2;
typedef struct ui32Vector3 {
	uint32 X;
	uint32 Y;
	uint32 Z;
} ui32Vector3;
typedef struct ui32Vector4 {
	uint32 X;
	uint32 Y;
	uint32 Z;
	uint32 W;
} ui32Vector4;

typedef struct i32Vector2 {
	int32 X;
	int32 Y;
} i32Vector2;
typedef struct i32Vector3 {
	int32 X;
	int32 Y;
	int32 Z;
} i32Vector3;
typedef struct i32Vector4 {
	int32 X;
	int32 Y;
	int32 Z;
	int32 W;
} i32Vector4;

typedef struct ui64Vector2 {
	uint64 X;
	uint64 Y;
} ui64Vector2;
typedef struct ui64Vector3 {
	uint64 X;
	uint64 Y;
	uint64 Z;
} ui64Vector3;
typedef struct ui64Vector4 {
	uint64 X;
	uint64 Y;
	uint64 Z;
	uint64 W;
} ui64Vector4;

typedef struct i64Vector2 {
	int64 X;
	int64 Y;
} i64Vector2;
typedef struct i64Vector3 {
	int64 X;
	int64 Y;
	int64 Z;
} i64Vector3;
typedef struct i64Vector4 {
	int64 X;
	int64 Y;
	int64 Z;
	int64 W;
} i64Vector4;

typedef i32Vector2 Vector2;
typedef i32Vector3 Vector3;
typedef i32Vector4 Vector4;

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

typedef struct Color { //32 BPP Color.
	uint8 R; //Red channel
	uint8 G; //Green channel
	uint8 B; //Blue channel
	uint8 A; //Alpha channel
} Color;

#endif