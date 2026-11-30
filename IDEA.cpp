#include "DataGenerators.h"
#include "Participants.h"
#include <string.h>
#include <stdexcept>
#include <random>
#include <string>

typedef unsigned char boolean;      /* values are TRUE or FALSE */
typedef unsigned char byte;         /* values are 0-255 */
typedef byte *byteptr;               /* a pointer to a byte */
typedef char *string;                /* pointer to ASCII character string */


#ifndef TRUE
#define FALSE 0
#define TRUE (!FALSE)
#endif /* if TRUE not already defined */

#ifndef min /* if min macro not already defined */
#define min(a,b) ((a)<(b) ? (a) : (b))
#define max(a,b) ((a)>(b) ? (a) : (b))
#endif /* if min macro not already defined */

#define IDEAKEYSIZE 16
#define IDEABLOCKSIZE 8

#define IDEAROUNDS 8
#define IDEAKEYLEN (6*IDEAROUNDS+4)

typedef struct {
    word16 ek[IDEAKEYLEN], dk[IDEAKEYLEN];
} idea_ctx;

/* End includes for IDEA.C */

#ifdef IDEA32 /* Use >16-bit temporaries */
#define low16(x) ((x) & 0xFFFF)
typedef unsigned int uint16; /* at LEAST 16 bits, maybe more */
#else
#define low16(x) (x) /* this is only applied to uint16's */
typedef word16 uint16;
#endif

#ifdef SMALL_CACHE

static uint16
mul( uint16 a,  uint16 b)
{
     word32 p;

    p = (word32)a * b;

    if (p) {
        b = low16(p);
        a = p >> 16;
        return (b - a) + (b < a);
    } else if (a) {
        return 1-b;
    } else {
        return 1-a;
    }
} /* mul */

#endif /* SMALL_CACHE */

static uint16
mulInv(uint16 x)
{
    uint16 t0, t1;
    uint16 q, y;

    if (x <= 1)
        return x; /* 0 and 1 are self-inverse */

    t1 = 0x10001L / x; /* Since x >= 2, this fits into 16 bits */
    y = 0x10001L % x;

    if (y == 1)
        return low16(1-t1);

    t0 = 1;

    do {
        q = x / y;
        x = x % y;
        t0 += q * t1;

        if (x == 1)
            return t0;

        q = y / x;
        y = y % x;
        t1 += q * t0;
    } while (y != 1);

    return low16(1-t1);
} /* mulInv */

static void
ideaExpandKey(byte const *userkey, word16 *EK)
{
    int i, j;

    for (j=0; j<8; j++) {
        EK[j] = (userkey[0]<<8) + userkey[1];
        userkey += 2;
    }

    for (i=0; j < IDEAKEYLEN; j++) {
        i++;
        EK[i+7] = EK[i & 7] << 9 | EK[(i+1) & 7] >> 7;
        EK += i & 8;
        i &= 7;
    }
} /* ideaExpandKey */

static void
ideaInvertKey(word16 const *EK, word16 DK[IDEAKEYLEN])
{
    int i;
    uint16 t1, t2, t3;
    word16 temp[IDEAKEYLEN];
    word16 *p = temp + IDEAKEYLEN;

    t1 = mulInv(*EK++);
    t2 = -*EK++;
    t3 = -*EK++;
    *--p = mulInv(*EK++);
    *--p = t3;
    *--p = t2;
    *--p = t1;

    for (i = 0; i < IDEAROUNDS-1; i++) {
        t1 = *EK++;
        *--p = *EK++;
        *--p = t1;

        t1 = mulInv(*EK++);
        t2 = -*EK++;
        t3 = -*EK++;
        *--p = mulInv(*EK++);
        *--p = t2;
        *--p = t3;
        *--p = t1;
    }

    t1 = *EK++;
    *--p = *EK++;
    *--p = t1;

    t1 = mulInv(*EK++);
    t2 = -*EK++;
    t3 = -*EK++;
    *--p = mulInv(*EK++);
    *--p = t3;
    *--p = t2;
    *--p = t1;

    /* Copy and destroy temp copy */
    memcpy(DK, temp, sizeof(temp));

    for (i=0; i<IDEAKEYLEN; i++)
        temp[i]=0;
} /* ideaInvertKey */

#ifdef SMALL_CACHE

#define MUL(x,y) (x = mul(low16(x),y))

#else /* !SMALL_CACHE */

#ifdef AVOID_JUMPS

#define MUL(x,y) \
    (x = low16(x-1), t16 = low16((y)-1), \
     t32 = (word32)x*t16 + x + t16 + 1, x = low16(t32), \
     t16 = t32>>16, x = (x-t16) + (x<t16))

#else /* !AVOID_JUMPS (default) */

#define MUL(x,y) \
    ((t16 = (y)) ? \
        (x=low16(x)) ? \
            t32 = (word32)x*t16, \
            x = low16(t32), \
            t16 = t32>>16, \
            x = (x-t16)+(x<t16) \
        : \
            (x = 1-t16) \
    : \
        (x = 1-x))

#endif
#endif

static word16 read16(const byte* data)
{
    return static_cast<word16>(
        (static_cast<std::uint32_t>(data[0]) << 8) |
        data[1]
    );
} //собирает одно 16-битное число из двух байтов

static void write16(byte* data, word16 value)
{
    data[0] = static_cast<byte>(value >> 8);
    data[1] = static_cast<byte>(value & 0xFF);
} //разбирает 16-битное число на два байта

static void
ideaCipher(byte *inbuf, byte *outbuf, word16 *key)
{
     uint16 x1, x2, x3, x4, s2, s3;

#ifndef SMALL_CACHE
     uint16 t16; /* Temporaries needed by MUL macro */
     word32 t32;
#endif

    int r = IDEAROUNDS;

    x1 = read16(inbuf);
    x2 = read16(inbuf + 2);
    x3 = read16(inbuf + 4);
    x4 = read16(inbuf + 6);

    do {
        MUL(x1, *key++);
        x2 += *key++;
        x3 += *key++;
        MUL(x4, *key++);

        s3 = x3;
        x3 ^= x1;
        MUL(x3, *key++);

        s2 = x2;
        x2 ^= x4;
        x2 += x3;
        MUL(x2, *key++);
        x3 += x2;

        x1 ^= x2;
        x4 ^= x3;

        x2 ^= s3;
        x3 ^= s2;
    } while (--r);

    MUL(x1, *key++);
    x3 += *key++;
    x2 += *key++;
    MUL(x4, *key);

    write16(outbuf, x1);
    write16(outbuf + 2, x3);
    write16(outbuf + 4, x2);
    write16(outbuf + 6, x4);
} /* ideaCipher */

void idea_key(idea_ctx *c, unsigned char *key)
{
    ideaExpandKey(key, c->ek);
    ideaInvertKey(c->ek, c->dk);
}

void idea_enc(idea_ctx *c, unsigned char *data, int blocks)
{
    int i;
    unsigned char *d = data;

    for (i=0; i<blocks; i++) {
        ideaCipher(d, d, c->ek);
        d += 8;
    }
}

void idea_dec(idea_ctx *c, unsigned char *data, int blocks)
{
    int i;
    unsigned char *d = data;

    for (i=0; i<blocks; i++) {
        ideaCipher(d, d, c->dk);
        d += 8;
    }
}

#include <stdio.h>

#ifndef BLOCKS
#ifndef KBYTES
#define KBYTES 1024
#endif
#define BLOCKS (64*KBYTES)
#endif

std::vector<Byte> idea_encrypt(std::vector<Byte> data)
{
    if (data.size() % BLOCK_SIZE != 0) {
        throw std::invalid_argument("IDEA requires a data size divisible by 8");
    }

    byte key[IDEAKEYSIZE];
    for (int i = 0; i < IDEAKEYSIZE; ++i) {
        key[i] = KEY[i];
    }

    idea_ctx context;
    idea_key(&context, key);

    for (std::size_t offset = 0; offset < data.size(); offset += BLOCK_SIZE) {
        ideaCipher(
            data.data() + offset,
            data.data() + offset,
            context.ek
        );
    }

    return data;
}

std::vector<Byte> idea_decrypt(std::vector<Byte> data)
{
    if (data.size() % BLOCK_SIZE != 0) {
        throw std::invalid_argument("IDEA requires a data size divisible by 8");
    }

    byte key[IDEAKEYSIZE];
    for (int i = 0; i < IDEAKEYSIZE; ++i) {
        key[i] = KEY[i];
    }

    idea_ctx context;
    idea_key(&context, key);

    for (std::size_t offset = 0; offset < data.size(); offset += BLOCK_SIZE) {
        ideaCipher(
            data.data() + offset,
            data.data() + offset,
            context.dk
        );
    }

    return data;
}

//Все нули
std::vector<Byte> GenerateBestDataIDEA(int size)
{
    if (size < 0 || size % BLOCK_SIZE != 0) {
        throw std::invalid_argument(
            "Data size must be nonnegative and divisible by 8"
        );
    }

    return std::vector<Byte>(size, 0);
}

// Повторяющийся текст
std::vector<Byte> GenerateNormalDataIDEA(int size)
{
    if (size <= 0 || size % BLOCK_SIZE != 0) {
        throw std::invalid_argument(
            "Size must be positive and divisible by 8"
        );
    }

    const std::string text =
        "This is a sample text for testing IDEA encryption. ";

    std::vector<Byte> data(size);

    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i] = static_cast<Byte>(text[i % text.size()]);
    }

    return data;
}

//Псевдослучайные данные
std::vector<Byte> GenerateWorstDataIDEA(int size)
{
    if (size <= 0 || size % BLOCK_SIZE != 0) {
        throw std::invalid_argument(
            "Size must be positive and divisible by 8"
        );
    }

    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(0, 255);

    std::vector<Byte> data(size);

    for (auto& value : data) {
        value = static_cast<Byte>(distribution(generator));
    }

    return data;
}