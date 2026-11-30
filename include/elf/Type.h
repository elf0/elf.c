#ifndef TYPE_H
#define TYPE_H

// License: Public Domain
// Author: elf0
// EMail: elf000@zoho.com

#if defined(__GNUC__) && defined(__BYTE_ORDER__)

#if defined(__ORDER_BIG_ENDIAN__) && (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define ELF_BIG_ENDIAN
#elif defined(__ORDER_LITTLE_ENDIAN__) &&                                      \
(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#define ELF_LITTLE_ENDIAN
#endif

#endif

// Boolean
#ifdef __UINT8_TYPE__
typedef __UINT8_TYPE__ B;
#else
typedef unsigned char B;
#endif
#define false 0
#define true 1

#ifdef __UINT8_TYPE__
typedef __UINT8_TYPE__ U8;
#else
typedef unsigned char U8;
#endif
#define U8_MAX 0xFF

//NOTICE: max=MAX_UINT, min=0 will be overflow
#define DEFINE_RANGE_FUNCTIONS(T, NAME) \
static inline T NAME##_CountInRange(T min, T max) { return max - min + 1; } \
    static inline T NAME##_IndexInRange(T value, T min) { return value - min; } \
    static inline B NAME##_InRange(T value, T min, T max) { \
      T index = value - min; \
      T range = max - min; \
      return index <= range; \
} \
    static inline B NAME##_NotInRange(T value, T min, T max) { \
      T index = value - min; \
      T range = max - min; \
      return index > range; \
}

DEFINE_RANGE_FUNCTIONS(U8,  U8)
DEFINE_RANGE_FUNCTIONS(U16, U16)
DEFINE_RANGE_FUNCTIONS(U32, U32)
DEFINE_RANGE_FUNCTIONS(U64, U64)


#ifdef __UINT16_TYPE__
typedef __UINT16_TYPE__ U16;
#else
typedef unsigned short U16;
#endif
#define U16_MAX 0xFFFF

#ifdef __UINT32_TYPE__
typedef __UINT32_TYPE__ U32;
#else
typedef unsigned int U32;
#endif
#define U24_MAX 0xFFFFFF
#define U32_MAX 0xFFFFFFFF

#ifdef __UINT64_TYPE__
typedef __UINT64_TYPE__ U64;
#else
typedef unsigned long U64;
#endif
#define U40_MAX 0xFFFFFFFFFF
#define U48_MAX 0xFFFFFFFFFFFF
#define U56_MAX 0xFFFFFFFFFFFFFF
#define U64_MAX 0xFFFFFFFFFFFFFFFF

#ifdef __INT8_TYPE__
typedef __INT8_TYPE__ I8;
#else
typedef signed char I8;
#endif

#ifdef __INT16_TYPE__
typedef __INT16_TYPE__ I16;
#else
typedef signed short I16;
#endif

#ifdef __INT32_TYPE__
typedef __INT32_TYPE__ I32;
#else
typedef signed int I32;
#endif

#ifdef __INT64_TYPE__
typedef __INT64_TYPE__ I64;
#else
typedef signed long I64;
#endif

typedef float F32;
typedef double F64;

#if defined(__x86_64__) || defined(_WIN64)
#define POINTER_BITS 64
#define POINTER_BYTES 8
typedef U64 U;
typedef I64 I;
typedef F64 F;
#else
#define POINTER_BITS 32
#define POINTER_BYTES 4
typedef U32 U;
typedef I32 I;
typedef F32 F;
#endif

// Character
typedef U8 C;
typedef U16 C16;
typedef U32 C32;

typedef U8 Byte;

typedef Byte *P;
#define null 0

// Error code
typedef U8 E8;
typedef U16 E16;
typedef U32 E32;
typedef U64 E64;
typedef U E;

// Result code
typedef I8 R8;
typedef I16 R16;
typedef I32 R32;
typedef I64 R64;
typedef I R;

#define U32_Align(v, a) (((v) + ((U32)a - 1)) & ~((U32)a - 1))

#define OffsetOf(Container, Member) ((size_t)&((Container *)0)->Member)

#define ContainerOf(pointer, Container, Member)                                \
((Container*)((U8*)(pointer) - OffsetOf(Container, Member)))

#define LOOP while (1)

#ifdef __x86_64__
#define U16_Get(p) (*(U16 *)(p))
#define U32_Get(p) (*(U32 *)(p))
#define U64_Get(p) (*(U64 *)(p))

#define I16_Get(p) (*(I16 *)(p))
#define I32_Get(p) (*(I32 *)(p))
#define I64_Get(p) (*(I64 *)(p))

#else

static inline U16 U16_Get(const void *p) {
  U16 v;
  memcpy(&v, p, 2);
  return v;
}

static inline U32 U32_Get(const void *p) {
  U32 v;
  memcpy(&v, p, 4);
  return v;
}

static inline U64 U64_Get(const void *p) {
  U64 v;
  memcpy(&v, p, 8);
  return v;
}

static inline I16 I16_Get(const void *p) {
  I16 v;
  memcpy(&v, p, 2);
  return v;
}

static inline I32 I32_Get(const void *p) {
  I32 v;
  memcpy(&v, p, 4);
  return v;
}

static inline I64 I64_Get(const void *p) {
  I64 v;
  memcpy(&v, p, 8);
  return v;
}

#endif

#ifdef ELF_BIG_ENDIAN

#define U16_BE(p) U16_Get(p)
#define U32_BE(p) U32_Get(p)
#define U64_BE(p) U64_Get(p)

#define I16_BE(p) I16_Get(p)
#define I32_BE(p) I32_Get(p)
#define I64_BE(p) I64_Get(p)

#if defined(__GNUC__) || defined(__clang__)

#define U16_LE(p) __builtin_bswap16(U16_Get(p))
#define U32_LE(p) __builtin_bswap32(U32_Get(p))
#define U64_LE(p) __builtin_bswap64(U64_Get(p))

#else

static inline U16 U16_LE(Byte *p) {
  U16 value = *p++;
  value |= *p << 8;
  return value;
}

static inline U32 U32_LE(Byte *p) {
  U32 value = *p++;
  value |= *p++ << 8;
  value |= *p++ << 16;
  value |= *p << 24;
  return value;
}

static inline U64 U64_LE(Byte *p) {
  U64 value = *p++;
  value |= *p++ << 8;
  value |= *p++ << 16;
  value |= *p++ << 24;
  value |= *p++ << 32;
  value |= *p++ << 40;
  value |= *p++ << 48;
  value |= *p << 56;
  return value;
}

#endif

#define I16_LE(p) ((I16)U16_LE(p))
#define I32_LE(p) ((I32)U32_LE(p))
#define I64_LE(p) ((I64)U64_LE(p))

#else

#define U16_LE(p) U16_Get(p)
#define U32_LE(p) U32_Get(p)
#define U64_LE(p) U64_Get(p)

#define I16_LE(p) I16_Get(p)
#define I32_LE(p) I32_Get(p)
#define I64_LE(p) I64_Get(p)

#ifdef __GNUC__

#define U16_BE(p) __builtin_bswap16(U16_Get(p))
#define U32_BE(p) __builtin_bswap32(U32_Get(p))
#define U64_BE(p) __builtin_bswap64(U64_Get(p))

#else

static inline U16 U16_BE(Byte *p) {
  U16 value = *p++;
  value <<= 8;
  value |= *p;
  return value;
}

static inline U32 U32_BE(U8 *p) {
  U32 value = *p++;
  value <<= 8;
  value |= *p++;
  value <<= 8;
  value |= *p++;
  value <<= 8;
  value |= *p;
  return value;
}

static inline U64 U64_BE(U8 *p) {
  U64 value = *p++;
  value <<= 8;
  value |= *p++;
  value <<= 8;
  value |= *p++;
  value <<= 8;
  value |= *p++;
  value <<= 8;
  value |= *p++;
  value <<= 8;
  value |= *p++;
  value <<= 8;
  value |= *p++;
  value <<= 8;
  value |= *p;
  return value;
}
#endif

#define I16_BE(p) ((I16)U16_BE(p))
#define I32_BE(p) ((I32)U32_BE(p))
#define I64_BE(p) ((I64)U64_BE(p))

#endif

static inline B Byte2_Equal(const Byte *pLeft, const Byte *pRight) {
  return U16_Get(pLeft) == U16_Get(pRight);
}

static inline B Byte4_Equal(const Byte *pLeft, const Byte *pRight) {
  return U32_Get(pLeft) == U32_Get(pRight);
}

static inline B Byte8_Equal(const Byte *pLeft, const Byte *pRight) {
  return U64_Get(pLeft) == U64_Get(pRight);
}

#endif // TYPE_H
