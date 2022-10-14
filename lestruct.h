/*
 *
 */
#ifndef LESTRUCT_H
#define LESTRUCT_H 1

#if !defined(MSDOS) && !defined(_WIN32)
# if defined(_MSC_VER) || defined(_QC) || \
     defined(__TURBOC__) || defined(__BORLANDC__) || defined(LSI_C)
#  define MSDOS 1
# endif
#endif

#if defined(MSDOS) || defined(_WIN16) || defined(_WIN32)
# define LITTLE_ENDIAN 1
# define DYNAMIC_BUS_ALIGN 1
#elif defined(__CYGWIN__) || defined(__MINGW32__)
# define LITTLE_ENDIAN 1
# define DYNAMIC_BUS_ALIGN 1
#endif

#if defined(MSDOS) || defined(_WIN16)
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef long int32_t;
typedef unsigned long uint32_t;
#else
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;
#endif

#if !defined(LITTLE_ENDIAN) && !defined(BIG_ENDIAN)
# ifdef __GNUC__
#  include <sys/endian.h>
#  if _BYTE_ORDER == _LITTLE_ENDIAN
#   define LITTLE_ENDIAN 1
#  else
#   define BIG_ENDIAN 1
#  endif
# else
#  error "Please define LITTLE_ENDIAN or BIG_ENDIAN macro!"
# endif
#endif

#define   l_u8(n)	((uint8_t)(n))
#define   l_s8(n)	((int8_t)(n))
#define   s_u8(n,v)	((n) = (uint8_t)(v))
#define   s_s8(n,v)	((n) = (int8_t)(v))
#ifdef LITTLE_ENDIAN
# if defined(DYNAMIC_BUS_ALIGN) || defined(ALIGNED16)
#  define   l_u16(n)	(*((uint16_t *)(n)))
#  define   l_s16(n)	(*((int16_t *)(n)))
#  define   s_u16(n,v)	(*((uint16_t *)(n)) = (v))
#  define   s_s16(n,v)	(*((int16_t *)(n)) = (v))
# else
#  define   l_u16(n)	((uint16_t)((((uint16_t)((n)[1])) << 8)|((n)[0])))
#  define   l_s16(n)	((int16_t)((((int16_t)((n)[1])) << 8)|((n)[0])))
#  define   s_u16(n,v)	\
    (((n)[0])=(uint8_t)(v)&0xff, ((n)[1])=(uint8_t)((v)>>8)&0xff)
#  define   s_s16(n,v)	s_u16(n,v)
# endif
# ifdef DYNAMIC_BUS_ALIGN
#  define   l_u32(n)	(*((uint32_t *)(n)))
#  define   l_s32(n)	(*((int32_t *)(n)))
#  define   s_u32(n,v)	(*((uint32_t *)(n)) = (v))
#  define   s_s32(n,v)	(*((int32_t *)(n)) = (v))
# else
#  define   l_u32(n)	\
    ((uint32_t)((((uint32_t)l_u16((uint8_t *)&(n)[2])) << 16) |	\
		(((uint32_t)l_u16((uint8_t *)&(n)[0])))))
#  define   l_s32(n)	\
    ((int32_t)((((uint32_t)l_u16((uint8_t *)&(n)[2])) << 16) |	    \
	       (((uint32_t)l_u16((uint8_t *)&(n)[0])))))
#  define   s_u32(n,v)	\
    (s_u16(&(n)[2],(v)>>16), s_u16(&(n)[0],(v)&0xffff))
#  define   s_s32(n,v)	s_u32(n,v)
# endif
#else /* BIG_ENDIAN */
# define   l_u16(n)	((uint16_t)((((uint16_t)((n)[0])) << 8)|((n)[1])))
# define   l_s16(n)	((int16_t)((((int16_t)((n)[0])) << 8)|((n)[1])))
# define   s_u16(n,v)	\
   (((n)[1])=(uint8_t)(v)&0xff, ((n)[0])=(uint8_t)((v)>>8)&0xff)
# define   s_s16(n,v)	s_u16(n,v)
# define   l_u32(n)	\
    ((uint32_t)((((uint32_t)l_u16((uint8_t *)&(n)[0])) << 16) |	    \
                (((uint32_t)l_u16((uint8_t *)&(n)[2])))))
# define   l_s32(n)	\
    ((int32_t)((((uint32_t)l_u16((uint8_t *)&(n)[0])) << 16) |	    \
	       (((uint32_t)l_u16((uint8_t *)&(n)[2])))))
# define   s_u32(n,v)	\
    (s_u16(&(n)[0],(v)>>16), s_u16(&(n)[2],(v)&0xffff))
# define   s_s32(n,v)	s_u32(n,v)
#endif

#endif /* LESTRUCT_H */
