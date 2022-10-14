#ifndef PCX_DATA_H
#define PCX_DATA_H

#if defined(_WIN32) && !defined(__GNUC__)
#pragma pack(1)
#endif

#ifndef DEFINED_XBYTE
#define DEFINED_XBYTE
typedef unsigned char _XBYTE;
#endif

typedef struct _PCX_HEADER {
    _XBYTE header_id;          /* must by 0x0a */
    _XBYTE revision;           /* 0: fixed-EGA, 2: mod-EGA, 3: no-pal */
                               /* 4: for Win, 5: 3.0 (include 24-bit) */
    _XBYTE encoding;           /* 0: none, 1: RLE */
    _XBYTE bit_depth;          /* may be 1, 2, 4, or 8 */
    _XBYTE min_x[2];
    _XBYTE min_y[2];
    _XBYTE max_x[2];
    _XBYTE max_y[2];
    _XBYTE h_dpi[2];
    _XBYTE v_dpi[2];
    _XBYTE ega_pallet[48];
    _XBYTE _res1;              /* must be zero */
    _XBYTE num_of_plane;       /* may be 1, 3 or 4 */
    _XBYTE line_bytes[2];
    _XBYTE pallet_mode[2];     /* 1: mono or color, 2: grayscale  */
    _XBYTE h_scrsize[2];
    _XBYTE v_scrsize[2];
    _XBYTE _res2[54];          /* must be zero */
} PCX_HEADER;

/*
 * bit_depth,  num_of_plane,  type
 *         4,             1,  16 color from a pallet
 *         8,             1,  256 color from a pallet
 *         8,             1,  256 shades of gray (pallet_mode == 2)
 *         4,             4,  4096 colors with 16 level trans.
 *         8,             3,  true color
 *         8,             4,  ture color with alpha
 *         1,             1,  2 colors mono
 *         1,             4,  16 color RGBi (revision == 0 or 3?)
 */
/*
 * DATA ; R, G, B, (A) plane..., padding to 1-2-4bytes between lines
 */
/*
 * 256 pallet is last of data (0x0C is leading byte)
 */

#endif /* PCX_DATA_H */

