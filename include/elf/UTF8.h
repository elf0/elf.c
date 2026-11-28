#ifndef UTF8_H
#define UTF8_H

//License: Public Domain
//Author: elf
//EMail: elf000@zoho.com

// Utf-8 max: F4 8F BF BF
// Utf-8 end: F4 90 80 80
// Unicode max: 0x10FFFF
// Unicode end: 0x110000
// Surrogate: [0xD800, 0xDFFF]
// BOM: EF BB BF

#define UNICODE_MAX 0x10FFFF
#define UNICODE_VALID(c32)   (c32 < 0x110000)
#define UNICODE_INVALID(c32) (c32 >= 0x110000)

//#define ERROR_UTF8 1
#ifndef ERROR_UTF8
#error "ERROR_UTF8 must be defined"
#endif
#define ERROR_UTF8_PARTIAL (ERROR_UTF8 + 0)
#define ERROR_UTF8_HEAD (ERROR_UTF8 + 1)
#define ERROR_UTF8_TAIL (ERROR_UTF8 + 2)
#define ERROR_UTF8_RANGE (ERROR_UTF8 + 3)
#define ERROR_UTF8_END (ERROR_UTF8 + 4)

inline static B UTF8_Valid0(C c0) {
  return c0 < 0x80 || c0 >= 0xC0 && c0 < 0xF5;
}

inline static B UTF8_Invalid0(C c0) {
  return c0 >= 0x80 && c0 < 0xC0 || c0 >= 0xF5;
}

// tail >= 0x80 && tail < 0xC0
inline static B UTF8_ValidTail(C tail) {
  return (tail & 0xC0) == 0x80;
}

inline static B UTF8_InvalidTail(C tail) {
  return (tail & 0xC0) != 0x80;
}

// c1 >= 0x80 && c1 < 0x90
inline static B UTF8_F4_Valid1(C c1) {
  return (c1 & 0xF0) == 0x80;
}

inline static B UTF8_F4_Invalid1(C c1) {
  return (c1 & 0xF0) != 0x80;
}

inline static U32 UTF8_Code2(C c0, C c1) {
  U32 c32;
  c32 = c0 & 0x1F;
  c32 <<= 6;
  c32 |= c1 & 0x3F;
  return c32;
}

inline static U32 UTF8_Code3(C c0, C c1, C c2) {
  U32 c32 = U32(c0 & 0x0F);
  c32 <<= 6;
  c32 |= U32(c1 & 0x3F);
  c32 <<= 6;
  c32 |= U32(c2 & 0x3F);
  return c32;
}

inline static U32 UTF8_Code4(C c0, C c1, C c2, C c3) {
  U32 c32 = U32(c0 & 0x0F);
  c32 <<= 6;
  c32 |= U32(c1 & 0x3F);
  c32 <<= 6;
  c32 |= U32(c2 & 0x3F);
  c32 <<= 6;
  c32 |= U32(c3 & 0x3F);
  return c32;
}

inline static const C *UTF8_Skip(const C *p) {
  U8 u8 = *p;
  if (u8 < 0x80) // 0xxxxxxx
    return p + 1;

  if (u8 < 0xE0) // 110xxxxx 10xxxxxx
    return p + 2;

  if (u8 < 0xF0) // 1110xxxx 10xxxxxx 10xxxxxx
    return p + 3;

  return p + 4; // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
}

inline static const C *UTF8_SkipTail(C cHead, const C *pTail) {
  if (cHead < 0xE0) // 110xxxxx 10xxxxxx
    return pTail + 1;

  if (cHead < 0xF0) // 1110xxxx 10xxxxxx 10xxxxxx
    return pTail + 2;

  return pTail + 3; // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
}

inline static const C *UTF8_SkipBackward(const C *pBegin, const C *pEnd) {
  while ((*--pEnd & 0xC0) == 0x80 && pEnd != pBegin);
  return pEnd;
}

inline static U64 UTF8_Count(const C *p, const C *pEnd) {
  U64 uCount = 0;
  while (p != pEnd) {
      ++uCount;
      C c = *p;
      if (c < 0x80) // 0xxxxxxx
        ++p;
      else if (c < 0xE0) // 110xxxxx 10xxxxxx
        p += 2;
      else if (c < 0xF0) // 1110xxxx 10xxxxxx 10xxxxxx
        p += 3;
      else
        p += 4; // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
    }
  return uCount;
}

//caller must input valid utf-8 string
inline static C32 UTF8_ReadTail(C32 cHead, const C **ppTail) {
  const C *p = *ppTail;
  if (cHead < 0xE0) { // 110xxxxx 10xxxxxx
      cHead &= 0x1F;
      cHead <<= 6;
      cHead |= *p++ & 0x3F;
    }
  else {
      if (cHead < 0xF0) { // 1110xxxx 10xxxxxx 10xxxxxx
          cHead &= 0x0F;
          cHead <<= 6;
          cHead |= *p++ & 0x3F;
          cHead <<= 6;
          cHead |= *p++ & 0x3F;
        }
      else { // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
          cHead &= 0x07;
          cHead <<= 6;
          cHead |= *p++ & 0x3F;
          cHead <<= 6;
          cHead |= *p++ & 0x3F;
          cHead <<= 6;
          cHead |= *p++ & 0x3F;
        }
    }
  *ppTail = p;
  return cHead;
}

//caller must input valid utf-8 string
inline static C32 UTF8_Read1(const C8 **ppString) {
  C32 c32;
  const C8 *p = *ppString;
  C8 c = *p++;
  if (c < 0x80) // 0xxxxxxx
    c32 = c;
  else {
      if (c < 0xE0) { // 110xxxxx 10xxxxxx(0x80 - 0x7FF)
          c32 = c & 0x1F;

          c32 <<= 6;
          c = *p++;
          c &= 0x3F;
          c32 |= c;
        }
      else {
          if (c < 0xF0) { // 1110xxxx 10xxxxxx 10xxxxxx(0x800 - 0xFFFF)
              c32 = c & 0x0F;

              c32 <<= 6;
              c = *p++;
              c &= 0x3F;
              c32 |= c;

              c32 <<= 6;
              c = *p++;
              c &= 0x3F;
              c32 |= c;
            }
          else { // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx(0x10000 - 0x10FFFF)
              c32 = c & 0x07;

              c32 <<= 6;
              c = *p++;
              c &= 0x3F;
              c32 |= c;

              c32 <<= 6;
              c = *p++;
              c &= 0x3F;
              c32 |= c;

              c32 <<= 6;
              c = *p++;
              c &= 0x3F;
              c32 |= c;
            }
        }
    }
  *ppString = p;
  return c32;
}

inline static C32 UTF8_Read3(const C8 **ppString) {
  C32 c32;
  const C8 *p = *ppString;
  C8 c = *p++;
  if (c >= 0xE0) {
      if (c < 0xF0) { // 1110xxxx 10xxxxxx 10xxxxxx
          //            assert(c0 < 0xD800 || c0 > 0xDFFF);
          c32 = c & 0x0F;

          c32 <<= 6;
          c = *p++;
          c &= 0x3F;
          c32 |= c;

          c32 <<= 6;
          c = *p++;
          c &= 0x3F;
          c32 |= c;
        }
      else { // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
          //            assert(c32 < 0x110000);
          c32 = c & 0x07;

          c32 <<= 6;
          c = *p++;
          c &= 0x3F;
          c32 |= c;

          c32 <<= 6;
          c = *p++;
          c &= 0x3F;
          c32 |= c;

          c32 <<= 6;
          c = *p++;
          c &= 0x3F;
          c32 |= c;
        }
    }
  else if (c >= 0x80)  { // 110xxxxx 10xxxxxx
      c32 = c & 0x1F;

      c32 <<= 6;
      c = *p++;
      c &= 0x3F;
      c32 |= c;
    }
  else
    c32 = c;
  *ppString = p;
  return c32;
}

inline static C32 UTF8_LowerRead(const C **ppString) {
  const C *p = *ppString;
  C32 c32;
  C c = *p++;
  if (c < 0x80) { // 0xxxxxxx
      U8 r = c - 'A';
      if (r < 26)
        c |= 0x20;

      c32 = c;
    }
  else {
      if (c < 0xE0) // 110xxxxx 10xxxxxx
        c32 = c & 0x1F;
      else {
          if (c < 0xF0) // 1110xxxx 10xxxxxx 10xxxxxx
            c32 = c & 0x0F;
          else { // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
              c32 = c & 0x07;
              c32 <<= 6;
              c32 |= *p++ & 0x3F;
            }
          c32 <<= 6;
          c32 |= *p++ & 0x3F;
        }
      c32 <<= 6;
      c32 |= *p++ & 0x3F;
    }
  *ppString = p;
  return c32;
}

inline static U32 UTF8_ReadZh(const C **pp) {
  const C *p = *pp;
  U32 uCode = *p;
  // 0xE3-0xEF
  if ((uCode - 0xE3) < 0xD) {
      uCode &= 0x0F;
      uCode <<= 6;
      uCode |= *++p & 0x3F;
      uCode <<= 6;
      uCode |= *++p & 0x3F;
      // if (uCode >= 0x4E00 && uCode < 0xA000 ||
      //     uCode >= 0x3400 && uCode < 0x4DC0 ||
      //     uCode >= 0xF900 && uCode < 0xFADA) {
      if ((uCode - 0x4E00) < 0x5200 || (uCode - 0x3400) < 0x19C0 ||
          (uCode - 0xF900) < 0x01DA) {
          *pp = ++p;
          return uCode;
        } else
        return 0;
    } else if (uCode == 0xF0) {
      uCode = *++p & 0x3F;
      uCode <<= 6;
      uCode |= *++p & 0x3F;
      uCode <<= 6;
      uCode |= *++p & 0x3F;
      // if (uCode >= 0x20000 && uCode < 0x323B0) {
      if ((uCode - 0x20000) < 0x123B0) {
          *pp = ++p;
          return uCode;
        } else
        return 0;
    } else
    return 0;
}

inline static C32 UTF8_Max(const C *p, const C *pEnd) {
  C32 cMax = 0;
  while (p != pEnd) {
      C32 c32 = UTF8_Read(&p);
      if (c32 > cMax)
        cMax = c32;
    }
  return cMax;
}

inline static U8 UTF8_NeedBytes(C32 code) {
  return code < 0x80? 1 : code < 0x0800? 2 : code < 0x10000? 3 : 4;
}

//pBuffer size should >= 4 bytes
//caller must input valid utf c32
inline static C8 *UTF8_Write(C8 *pBuffer, C32 code) {
  C8 *p = pBuffer;
  if (code < 0x80) // 0xxxxxxx
    *p++ = code;
  else {
      if (code < 0x0800) { // 110xxxxx 10xxxxxx
          *p++ = 0xC0 | (code >> 6);
          *p++ = 0x80 | (code & 0x3F);
        }
      else {
          if (code < 0x10000) {//1110xxxx 10xxxxxx 10xxxxxx
              //            assert(code < 0xD800 || code > 0xDFFF);
              *p++ = 0xE0 | (code >> 12);
              *p++ = 0x80 | ((code >> 6) & 0x3F);
              *p++ = 0x80 | (code & 0x3F);
            }
          else {//11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
              //            assert(code < 0x110000);
              *p++ = 0xF0 | (code >> 18);
              *p++ = 0x80 | ((code >> 12) & 0x3F);
              *p++ = 0x80 | ((code >> 6) & 0x3F);
              *p++ = 0x80 | (code & 0x3F);
            }
        }
    }
  return p;
}

inline static C *UTF8_WriteU8_10(C *p, U8 u8) {
  do
    *--p = (u8 % 10) | '0';
  while (u8 /= 10);
  return p;
}

inline static C *UTF8_WriteU16_10(C *p, U16 u16) {
  do
    *--p = (U8)(u16 % 10) | '0';
  while (u16 /= 10);
  return p;
}

inline static C *UTF8_WriteU32_10(C *p, U32 u32) {
  do
    *--p = (U8)(u32 % 10) | '0';
  while (u32 /= 10);
  return p;
}

inline static C *UTF8_WriteU64_10(C *p, U64 u64) {
  do
    *--p = (U8)(u64 % 10) | '0';
  while (u64 /= 10);
  return p;
}

#define HEX_CHARS_UPPER "0123456789ABCDEF"
#define HEX_CHARS_LOWER "0123456789abcdef"

inline static C *UTF8_WriteU8_16(C *p, U8 u8, const C *szCharTable) {
  do
    *--p = szCharTable[u8 & 0xF];
  while (u8 >>= 4);
  return p;
}

inline static C *UTF8_WriteU16_16(C *p, U16 u16, const C *szCharTable) {
  do
    *--p = szCharTable[u16 & 0xF];
  while (u16 >>= 4);
  return p;
}

inline static C *UTF8_WriteU32_16(C *p, U32 u32, const C *szCharTable) {
  do
    *--p = szCharTable[u32 & 0xF];
  while (u32 >>= 4);
  return p;
}

inline static C *UTF8_WriteU64_16(C *p, U64 u64, const C *szCharTable) {
  do
    *--p = szCharTable[u64 & 0xF];
  while (u64 >>= 4);
  return p;
}

inline static B UTF8_Valid(const C *p, const C *pEnd) {
  while (p != pEnd) {
      C32 c32 = *p++;
      // 0xxxxxxx
      if (c32 > 0x7F) {
          if (c32 < 0xE0) { // 110xxxxx 10xxxxxx
              if (c32 < 0xC2 || p == pEnd)
                return 0;
            }
          else {
              if (c32 < 0xF0) { // 1110xxxx 10xxxxxx 10xxxxxx
                  if (p + 1 >= pEnd)
                    return 0;
                }
              else { // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
                  if (p + 2 >= pEnd)
                    return 0;

                  C t = *p++ - 0x80;
                  if (t > 0x3F)
                    return 0;

                  if (((c32 << 6) | t) > 0x3D0F)
                    return 0;
                }
              if ((C)(*p++ - 0x80) > 0x3F)
                return 0;
            }
          if ((C)(*p++ - 0x80) > 0x3F)
            return 0;
        }
    }
  return 1;
}

inline static C32 UTF8_Parse(C **pp, C *pEnd) {
  C *p = *pp;
  C32 uCode = *p++;
  if (uCode >= 0x80) {
      if (uCode < 0xE0) { // 110xxxxx 10xxxxxx
          if (uCode < 0xC2)
            return ERROR_UTF8_HEAD;

          uCode &= 0x1F;
        }
      else {
          if (uCode < 0xF0) // 1110xxxx 10xxxxxx 10xxxxxx
            uCode &= 0x0F;
          else { // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
              if (uCode >= 0xF8)
                return ERROR_UTF8_HEAD;

              uCode &= 0x07;
              if (p == pEnd)
                return ERROR_UTF8_PARTIAL;

              C t = *p++ - 0x80;
              if (t >= 0x40)
                return ERROR_UTF8_TAIL;

              uCode <<= 6;
              uCode |= t;
              if (uCode >= 0x110)
                return ERROR_UTF8_RANGE;
            }
          if (p == pEnd)
            return ERROR_UTF8_PARTIAL;

          C t = *p++ - 0x80;
          if (t >= 0x40)
            return ERROR_UTF8_TAIL;

          uCode <<= 6;
          uCode |= t;
        }
      if (p == pEnd)
        return ERROR_UTF8_PARTIAL;

      C t = *p++ - 0x80;
      if (t >= 0x40)
        return ERROR_UTF8_TAIL;

      uCode <<= 6;
      uCode |= t;
    }
  *pp = p;
  return uCode;
}

inline static U64 UTF8_ParseCount(const C **ppBegin, const C *pEnd) {
  U64 uCount = 0;
  const C *p = *ppBegin;
  while (p != pEnd) {
      C32 c32 = *p++;
      // 0xxxxxxx
      if (c32 > 0x7F) {
          if (c32 < 0xE0) { // 110xxxxx 10xxxxxx
              if (c32 < 0xC2 || p == pEnd) {
                  uCount |= 0x8000000000000000;
                  break;
                }
            }
          else {
              if (c32 < 0xF0) { // 1110xxxx 10xxxxxx 10xxxxxx
                  if (p + 1 >= pEnd) {
                      uCount |= 0x8000000000000000;
                      break;
                    }
                }
              else { // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
                  if (c32 > 0xF4 || p + 2 >= pEnd) {
                      uCount |= 0x8000000000000000;
                      break;
                    }
                  c32 &= 0x07;
                  C t = *p++ - 0x80;
                  if (t > 0x3F) {
                      uCount |= 0x8000000000000000;
                      break;
                    }
                  c32 <<= 6;
                  c32 |= t;
                  if (c32 > 0x10F) {
                      uCount |= 0x8000000000000000;
                      break;
                    }
                }
              C t = *p++ - 0x80;
              if (t > 0x3F) {
                  uCount |= 0x8000000000000000;
                  break;
                }
            }
          C t = *p++ - 0x80;
          if (t > 0x3F) {
              uCount |= 0x8000000000000000;
              break;
            }
        }
      ++uCount;
    }
  *ppBegin = p;
  return uCount;
}

#endif //UTF8_H


