/*
 * Windows BMP format
 */

#ifndef WIN_BMP_H
#define WIN_BMP_H

#if defined(__GNUC__)
#define ZEROARRAY
#define PACKED		__attribute__((packed))
#elif defined(_MSC_VER) || defined(__TURBOC__) || defined(__BORLANDC__)
#define ZEROARRAY
#define PACKED
#else
#define ZEROARRAY	1
#define PACKED
#endif

#if defined(_WIN32) && !defined(__GNUC__)
#pragma pack(1)
#endif

#ifndef DEFINED_XBYTE
#define DEFINED_XBYTE
typedef unsigned char _XBYTE;
#endif

typedef struct _BITMAPFILEHEADER {
    _XBYTE u16_bfType[2];
    _XBYTE u32_bfSize[4];
    _XBYTE u16_bfReserved1[2];
    _XBYTE u16_bfReserved2[2];
    _XBYTE u32_bfOffBits[4];
} PACKED BITMAPFILEHEADER;

typedef struct _BITMAPCOREHEADER {
    _XBYTE u32_bcSize[4];
    _XBYTE s16_bcWidth[2];
    _XBYTE s16_bcHeight[2];
    _XBYTE u16_bcPlanes[2];
    _XBYTE u16_bcBitCount[2];
} PACKED BITMAPCOREHEADER;

typedef struct _BITMAPINFOHEADER{
    _XBYTE u32_biSize[4];
    _XBYTE s32_biWidth[4];
    _XBYTE s32_biHeight[4];
    _XBYTE u16_biPlanes[2];
    _XBYTE u16_biBitCount[2];
    _XBYTE u32_biCompression[4];
    _XBYTE u32_biSizeImage[4];
    _XBYTE s32_biXPixPerMeter[4];
    _XBYTE s32_biYPixPerMeter[4];
    _XBYTE u32_biClrUsed[4];
    _XBYTE u32_biClrImporant[4];
} BITMAPINFOHEADER;

#if defined(_WIN32) && !defined(__GNUC__)
#pragma pack()
#endif

#endif /* WIN_BMP_H */
