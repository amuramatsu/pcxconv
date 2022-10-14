/*
 * Windows BMP to PCX conveter
 *   Copyright (C) 2022 MURAMATSU Atsushi
 *
 * In MS-DOS, please compile this file with Compact or Large model
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#include "pcx_data.h"
#include "win_bmp.h"
#include "lestruct.h"

#ifndef MAXPATH
#if defined(MSDOS) || defined(_WIN16)
#define MAXPATH 255
#else
#define MAXPATH 8192
#endif
#endif

typedef unsigned char BYTE;
#define TRUE	1
#define	FALSE	0

int load_bmp_header(FILE *f,
		    int32_t *width, int32_t *height, int32_t *bit_count,
		    uint32_t *data_offset, BYTE *pallet);
void convert(const char *infile, const char *outfile, int always_256pallet);

void
help(const char *name)
{
    printf("This command is create ZSoft Paintbrush's PCX file from\n"
	   "    uncompressed 1-/4-/8- bit Windows BMP file\n\n"); 
    printf("Usage: %s [-p] IMAGE.bmp\n", name);
    printf("       create IMAGE.pcx file\n");
    printf("       -p : always add 256 pallet\n");
}

int
main(int argc, char *argv[])
{
    int i;
    int always_256pallet = FALSE;

    if (argc <= 1) {
	help(argv[0]);
	exit(1);
    }
    i = 1;
    while (i < argc && argv[i][0] == '-') {
	switch (argv[i][1]) {
	case 'p':
	    always_256pallet = TRUE;
	    break;

	case 'h':
	    help(argv[0]);
	    exit(1);
	    break;
	}
	i++;
    }

    while (i < argc) {
	char *p1, *p2;
	const char *infile = argv[i];
	char outfile[MAXPATH];
	
	strncpy(outfile, infile, sizeof(outfile)-1-4);
	outfile[sizeof(outfile)-1-4] = '\0';
	p1 = strrchr(outfile, '/');
#if defined(MSDOS) || defined(_WIN16) || defined(_WIN32)
	p2 = strrchr(outfile, '\\');
	if (p2 > p1) p1 = p2;
#endif
	p2 = strrchr(outfile, '.');
	if (p1 < p2) {
	    strcpy(p2, ".pcx");
	}
	else {
	    strcat(outfile, ".pcx");
	}
	
	convert(infile, outfile, always_256pallet);
	i++;
    }
    
    return 0;
}

static BYTE pallet[256*3];
void
convert(const char *infile, const char *outfile, int always_256pallet)
{
    FILE *input, *output;
    int xbyte, xbyte_bmp;
    BYTE *buf;
    uint32_t bufsize;
    int32_t width, height, bit_count;
    uint32_t data_offset;
    unsigned int x, y;
    
    if ((input = fopen(infile, "rb")) == NULL) {
	fprintf(stderr, "Error: Cannot open inputfile \"%s\"\n", infile);
	return;
    }
    memset(pallet, 0, sizeof(pallet));
    if (!load_bmp_header(input, &width, &height, &bit_count,
			 &data_offset, pallet)) {
	fclose(input);
	return;
    }
    
    if ((output = fopen(outfile, "wb")) == NULL) {
	fprintf(stderr, "Error: Cannot open outputfile \"%s\"\n", outfile);
	fclose(input);
	return;
    }
    xbyte = ((width * bit_count + 7) / 8 + 1) & ~0x0001;
    xbyte_bmp = ((width * bit_count + 7) / 8 + 3) & ~0x0003;
    
    bufsize = xbyte;
    if (bufsize < sizeof(PCX_HEADER))
	buf = malloc(sizeof(PCX_HEADER));
    else
	buf = malloc(bufsize);
    if (buf == NULL) {
	fprintf(stderr,
		"Error: Cannot allocate memory (size: %ld)\n",
		(long)bufsize);
	fclose(output);
	fclose(input);
	return;
    }
    
    /* output PCX headers */
    memset(buf, 0, sizeof(PCX_HEADER));
    s_u8(((PCX_HEADER *)buf)->header_id, 0x0a);
    s_u8(((PCX_HEADER *)buf)->revision, bit_count == 8 ? 5 : 2);
    s_u8(((PCX_HEADER *)buf)->encoding, 1);
    s_u8(((PCX_HEADER *)buf)->bit_depth, bit_count);
    s_u16(((PCX_HEADER *)buf)->min_x, 0);
    s_u16(((PCX_HEADER *)buf)->min_y, 0);
    s_u16(((PCX_HEADER *)buf)->max_x, width-1);
    s_u16(((PCX_HEADER *)buf)->max_y, height-1);
    s_u16(((PCX_HEADER *)buf)->h_dpi, 96);
    s_u16(((PCX_HEADER *)buf)->v_dpi, 96);
    s_u8(((PCX_HEADER *)buf)->num_of_plane, 1);
    s_u16(((PCX_HEADER *)buf)->line_bytes, xbyte);
    s_u16(((PCX_HEADER *)buf)->pallet_mode, 1);
    s_u16(((PCX_HEADER *)buf)->h_scrsize, width);
    s_u16(((PCX_HEADER *)buf)->v_scrsize, height);
    if (bit_count == 1 || bit_count == 4)
	memcpy(((PCX_HEADER *)buf)->ega_pallet, pallet, 48);
    
    if (fwrite(buf, sizeof(PCX_HEADER), 1, output) != 1)
	goto error;
    
    for (y = 0; y < height; y++) {
	int dat, dat_len;
    
	memset(buf, 0, bufsize);
	fseek(input, data_offset + (height - y - 1)*xbyte_bmp, SEEK_SET);
	for (x = 0; x < xbyte; x++) {
	    int ch = fgetc(input);
	    if (ch == EOF) goto error;
	    buf[x] = ch & 0xff;
	}
	
	/* output with RLE encode */
	dat = buf[0] & 0xff;
	dat_len = 0;
	for (x = 1; x < xbyte; x++) {
	    int next_dat = buf[x] & 0xff;
	    if (dat == next_dat) {
		dat_len++;
		if (dat_len < 63)
		    continue;
		dat_len--;
	    }
	    if (dat_len != 0)
		fputc(0xC1 + dat_len, output);
	    else if (dat >= 0xC0)
		fputc(0xC1, output);
	    fputc(dat, output);
	    dat_len = 0;
	    dat = next_dat;
	}
	if (dat_len != 0)
	    fputc(0xC1 + dat_len, output);
	else if (dat >= 0xC0)
	    fputc(0xC1, output);
	fputc(dat, output);
    }

    /* output 256 color pallet */
    if (always_256pallet || bit_count == 8) {
	fputc(0x0C, output);
	if (fwrite(pallet, sizeof(pallet), 1, output) != 1)
	    goto error;
    }
    
    free(buf);
    fclose(output);
    fclose(input);
    return;

 error:
    fprintf(stderr, "Error: I/O error\n");
    if (buf != NULL)
	free(buf);
    fclose(output);
    fclose(input);
    return;
}

int
load_bmp_header(FILE *f,
		int32_t *width, int32_t *height, int32_t *bit_count,
		uint32_t *data_offset, BYTE *pallet)
{
    BYTE buf[sizeof(BITMAPINFOHEADER)];
    int pallet_has_4bytes;
    int pallet_num;
    int i;
    
    if (fread(buf, sizeof(BITMAPFILEHEADER), 1, f) != 1) {
	fprintf(stderr, "Error: Input file should not Windows BMP\n");
	return FALSE;
    }
    if (buf[0] != 'B' || buf[1] != 'M') {
	fprintf(stderr, "Error: Input file should not Windows BMP\n");
	return FALSE;
    }
    
    *data_offset = l_u32(((const BITMAPFILEHEADER *)buf)->u32_bfOffBits);
    if (fread(buf, sizeof(BITMAPCOREHEADER), 1, f) != 1) {
	fprintf(stderr, "Error: Input file should not Windows BMP\n");
	return FALSE;
    }
    if (l_u32(((const BITMAPCOREHEADER *)buf)->u32_bcSize)
	== sizeof(BITMAPCOREHEADER)) {
	/* OS/2 v1 bitmap */
	
	pallet_has_4bytes = FALSE;
	*width = l_s16(((const BITMAPCOREHEADER *)buf)->s16_bcWidth);
	*height = l_s16(((const BITMAPCOREHEADER *)buf)->s16_bcHeight);
	*bit_count = l_u16(((const BITMAPCOREHEADER *)buf)->u16_bcPlanes)
	    * l_u16(((const BITMAPCOREHEADER *)buf)->u16_bcBitCount);
	pallet_num = 0;
    }
    else {
	uint32_t header_size;
	if (fread(buf + sizeof(BITMAPCOREHEADER),
		  sizeof(BITMAPINFOHEADER) - sizeof(BITMAPCOREHEADER),
		  1, f) != 1) {
	    fprintf(stderr, "Error: BMP header input error\n");
	    return FALSE;
	}
	header_size = l_u32(((const BITMAPINFOHEADER *)buf)->u32_biSize);
	for (i = header_size - sizeof(BITMAPINFOHEADER); i > 0; --i) {
	    /* skip extended headers */
	    if (fgetc(f) == EOF) {
		fprintf(stderr, "Error: BMP header input error\n");
		return FALSE;
	    }
	}
	
	if (l_u32(((const BITMAPINFOHEADER *)buf)->u32_biCompression) != 0) {
	    fprintf(stderr,
		    "Error: Compressed BMP is not supported (method:%d)\n",
		    (int)l_u32(((const BITMAPINFOHEADER *)buf)
			       ->u32_biCompression));
	    return FALSE;
	}
	pallet_has_4bytes = TRUE;
	*width = l_s32(((const BITMAPINFOHEADER *)buf)->s32_biWidth);
	*height = l_s32(((const BITMAPINFOHEADER *)buf)->s32_biHeight);
	*bit_count = l_u16(((const BITMAPINFOHEADER *)buf)->u16_biPlanes)
	    * l_u16(((const BITMAPINFOHEADER *)buf)->u16_biBitCount);
	pallet_num = l_u32(((const BITMAPINFOHEADER *)buf)->u32_biClrUsed);
    }

    if (*width <= 0 || *width > 32767 || *height <= 0 || *height > 32767) {
	fprintf(stderr,
#ifdef MSDOS
		"Error: This BMP is too large size (%ldx%ld)\n",
#else
		"Error: This BMP is too large size (%dx%d)\n",
#endif
		*width, *height);
	return FALSE;
    }
    if (*bit_count != 1 && *bit_count != 4 && *bit_count != 8) {
	fprintf(stderr,
		"Error: Depth %d is not supported\n", (int)*bit_count);
	return FALSE;
    }
    if (pallet_num <= 0 || pallet_num > 256)
	pallet_num = 1 << *bit_count;
    for (i = 0; i < pallet_num; i++) {
	pallet[i*3+2] = fgetc(f); // B
	pallet[i*3+1] = fgetc(f); // G
	pallet[i*3+0] = fgetc(f); // R
	if (pallet_has_4bytes) (void)fgetc(f);
    }
    return TRUE;
}
