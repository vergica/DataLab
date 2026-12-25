/* 
 * CS:APP Data Lab 
 * 
 * He Junheng (24301170006)
 * 
 * bits.c - Source file with your solutions to the Lab.
 *          This is the file you will hand in to your instructor.
 */

#include "bits.h"

// P1
/* 
 * signMask - return a mask with only the most significant bit set (0x80000000)
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 2
 *   Rating: 1
 */
int signMask(void) {
  return 1 << 31;
}

// P2
/* 
 * bitXor - x^y using only ~ and & 
 *   Example: bitXor(4, 5) = 1, bitXor(7, 7) = 0
 *   Legal ops: ~ &
 *   Max ops: 8
 *   Rating: 2
 */
int bitXor(int x, int y) {
  return ~(~x & ~y) & ~(x & y);
}

// P3
/*
 * negativePart - return -x if x < 0, otherwise return 0
 *   Examples: negativePart(-10) = 10, negativePart(5) = 0
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 6
 *   Rating: 3
 */
int negativePart(int x){
  int mask = x >> 31;
  return (~x + 1) & mask;
}


// P4
/*
 * copyByteWithin - copy byte src of x to byte dst, leaving all other bytes unchanged
 *   Bytes are numbered from 0 (least significant) to 3 (most significant).
 *   You can assume 0 <= src <= 3 and 0 <= dst <= 3.
 *   Example: copyByteWithin(0x11223344, 0, 2) = 0x11443344
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 12
 *   Rating: 4
 */
int copyByteWithin(int x, int src, int dst) {
  int srcShift = src << 3;
  int dstShift = dst << 3;
  int byteVal = (x >> srcShift) & 0xFF;
  int clearMask = ~(0xFF << dstShift);
  return (x & clearMask) | (byteVal << dstShift);
}

// P5
/* 
 * logicalShift - shift x to the right by n bits, using a logical shift
 *   Can assume that 0 <= n <= 31
 *   Examples: logicalShift(0x87654321,4) = 0x08765432
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 20
 *   Rating: 4
 */
int logicalShift(int x, int n) {
  int mask = ~(((1 << 31) >> n) << 1);
  return (x >> n) & mask;
}

// P6
/*
 * swapNibblePairs - swap the low and high 4 bits within each byte of x
 *   Examples: swapNibblePairs(0xAB) = 0xBA
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 18
 *   Rating: 4
 */
int swapNibblePairs(int x) {
  int m16 = 0x0F | (0x0F << 8);
  int mask = m16 | (m16 << 16);
  return ((x & mask) << 4) | ((x >> 4) & mask);
}

// P7
/*
 * secondLowestZeroBit - return a mask that marks the position of the second least significant 0 bit
 *   Examples: secondLowestZeroBit(0xFFFFFFFA) = 0x4, secondLowestZeroBit(0x7FFFFFFF) = 0
 *             secondLowestZeroBit(-1) = 0
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 8
 *   Rating: 4
 */
int secondLowestZeroBit(int x) {
  int y = x | (x + 1);
  return ~y & (y + 1);
}

// P8
/*
 * oddParity - return the odd parity bit of x, that is,
 *      when the number of 1s in the binary representation of x is even, then the return 1, otherwise return 0.
 *   Examples: oddParity(5) = 1, oddParity(7) = 0
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 56
 *   Rating: 5
 */
int oddParity(int x) {
  x = x ^ (x >> 16);
  x = x ^ (x >> 8);
  x = x ^ (x >> 4);
  x = x ^ (x >> 2);
  x = x ^ (x >> 1);
  return (~x) & 1;
}

// P9
/* 
 * rotateRightBits - rotate x to right by n bits
 *   you can assume n >= 0
 *   Examples: rotateRightBits(0x12345678, 8) = 0x78123456
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 16
 *   Rating: 5
 */
int rotateRightBits(int x, int n) {
  int k = n & 31;
  int mask = ~(((1 << 31) >> k) << 1);
  int right = (x >> k) & mask;
  int left = (x << (31 ^ k)) << 1;
  return right | left;
}

// P10
/*
 * roundEvenPow2 - round nonnegative x to the nearest multiple of 2^n.
 *   If x is exactly halfway between two multiples, choose the multiple whose
 *   quotient by 2^n is even.
 *   You can assume 0 <= x <= 0x3fffffff and 1 <= n <= 16.
 *   Examples: roundEvenPow2(10, 2) = 8, roundEvenPow2(14, 2) = 16
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 24
 *   Rating: 5
 */
int roundEvenPow2(int x, int n) {
  int neg1 = ~0;
  int half = 1 << (n + neg1);
  int lsb = (x >> n) & 1;
  int bias = half + neg1 + lsb;
  return ((x + bias) >> n) << n;
}

// P11
/* 
 * midpointTowardFirst - return the exact mathematical midpoint (x+y)/2
 *   without overflow. If the exact midpoint lies halfway between two
 *   integers, choose the adjacent integer that is closer to the first
 *   argument x.
 *   Examples: midpointTowardFirst(4, 7) = 5,
 *             midpointTowardFirst(7, 4) = 6
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 32
 *   Rating: 5
 */
int midpointTowardFirst(int x, int y) {
  int xr = x ^ y;
  int floorAvg = (x & y) + (xr >> 1);
  int diffSign = xr >> 31;
  int yMinusX = y + (~x) + 1;
  int xGtY = ((diffSign & y) | ((~diffSign) & yMinusX)) >> 31;
  return floorAvg + (xr & xGtY & 1);
}


// P12
/* 
 * isBetweenEitherOrder - return 1 when x lies in the inclusive interval whose
 *   endpoints are a and b. The endpoints may be given in either order.
 *   Example: isBetweenEitherOrder(5, 8, 3) = 1.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 48
 *   Rating: 7
 */
int isBetweenEitherOrder(int x, int a, int b) {
  int negX = (~x) + 1;
  int negA = (~a) + 1;
  int negB = (~b) + 1;
  int xa = x ^ a;
  int xb = x ^ b;
  int nxa = ~xa;
  int nxb = ~xb;
  int xLtA = (xa & x) | (nxa & (x + negA));
  int xLtB = (xb & x) | (nxb & (x + negB));
  int aLtX = (xa & a) | (nxa & (a + negX));
  int bLtX = (xb & b) | (nxb & (b + negX));
  int outside = ((xLtA & xLtB) | (aLtX & bLtX)) >> 31;
  return !outside;
}

// P13
/* 
 * mul5Sat - return x*5, and if x*5 overflow, change the result to 
 * INT_MAX(0x7fffffff) or INT_MIN(0x80000000) correspondingly
 *   Examples: mul5Sat(1) = 0x5, mul5Sat(0x40000000) = 0x7fffffff
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 30
 *   Rating: 7
 */
int mul5Sat(int x) {
  int x2 = x + x;
  int x4 = x2 + x2;
  int x5 = x4 + x;
  int ov = ((x ^ x2) | (x ^ x4) | (x ^ x5)) >> 31;
  int s = x >> 31;
  int sat = (1 << 31) ^ (~s);
  return (ov & sat) | ((~ov) & x5);
}

// P14
/* 
 * classifyAdd3 - classify the exact mathematical sum x+y+z.
 *   Return 1 if the sum is greater than INT_MAX, -1 if it is less than
 *   INT_MIN, and 0 otherwise. You may not use a wider integer type.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 52
 *   Rating: 7
 */
int classifyAdd3(int x, int y, int z) {
  int xy = x + y;
  int s = xy + z;
  int nx = ~x;
  int ny = ~y;
  int nxy = ~xy;
  int nz = ~z;
  int ns = ~s;
  int p1 = ((nx & ny & xy) >> 31) & 1;
  int p2 = ((nxy & nz & s) >> 31) & 1;
  int n1 = (x & y & nxy) >> 31;
  int n2 = (xy & z & ns) >> 31;
  return p1 + p2 + n1 + n2;
}

// P15
/*
 * floatScaleThreeHalves - Return bit-level equivalent of expression f*3/2 for
 *   floating point argument f.
 *   Both the argument and result are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representation of
 *   single-precision floating point values.
 *   Use round-to-nearest-even. Preserve the sign of both +0 and -0.
 *   When argument is NaN, return argument.
 *   Legal ops: Any integer / unsigned operations incl. ||, &&. also if, while
 *   Max ops: 60
 *   Rating: 7
 */
unsigned floatScaleThreeHalves(unsigned uf) {
  unsigned sign = uf & 0x80000000u;
  unsigned exp = (uf >> 23) & 0xFFu;
  unsigned frac = uf & 0x7FFFFFu;
  unsigned m;
  unsigned m3;
  unsigned res;
  unsigned rem;

  if (exp == 0xFFu) {
    return uf;
  }
  if (exp == 0u) {
    res = frac + (frac >> 1);
    if ((frac & 1u) && (res & 1u)) {
      res = res + 1u;
    }
    return sign | res;
  }
  m = 0x800000u | frac;
  m3 = m + m + m;
  if (m3 < 0x2000000u) {
    res = m3 >> 1;
    if ((m3 & 1u) && (res & 1u)) {
      res = res + 1u;
    }
    if (res == 0x1000000u) {
      res = res >> 1;
      exp = exp + 1u;
    }
  } else {
    res = m3 >> 2;
    rem = m3 & 3u;
    if (rem > 2u || (rem == 2u && (res & 1u))) {
      res = res + 1u;
    }
    exp = exp + 1u;
  }
  if (exp >= 0xFFu) {
    return sign | 0x7F800000u;
  }
  return sign | (exp << 23) | (res & 0x7FFFFFu);
}

// P16
/* 
 * floatRoundEven - round the floating-point value represented by uf to the
 *   nearest integer, with halfway cases rounded to the even integer. Return
 *   the bit-level representation of that integer as a single-precision float.
 *   If rounding produces zero, preserve the input sign; thus a negative
 *   value that rounds to zero returns -0. When uf is NaN or infinity,
 *   return uf unchanged.
 *   Legal ops: Any integer / unsigned operations incl. ||, &&. also if, while
 *   Max ops: 65
 *   Rating: 10
 */
unsigned floatRoundEven(unsigned uf) {
  unsigned sign = uf & 0x80000000u;
  unsigned exp = (uf >> 23) & 0xFFu;
  unsigned frac = uf & 0x7FFFFFu;
  unsigned shift;
  unsigned mask;
  unsigned half;
  unsigned rem;
  unsigned lsb;
  unsigned res;

  if (exp >= 150u) {
    return uf;
  }
  if (exp < 126u) {
    return sign;
  }
  if (exp == 126u) {
    if (frac == 0u) {
      return sign;
    }
    return sign | 0x3F800000u;
  }
  shift = 150u - exp;
  mask = (1u << shift) - 1u;
  half = 1u << (shift - 1u);
  rem = uf & mask;
  lsb = (uf >> shift) & 1u;
  res = uf & (~mask);
  if (rem > half || (rem == half && lsb)) {
    res = res + (1u << shift);
  }
  return res;
}

// P17
/*
 * float_i2f - Return bit-level equivalent of expression (float) x.
 *   Result is returned as unsigned int, but
 *   it is to be interpreted as the bit-level representation of a
 *   single-precision floating point values.
 *   Legal ops: Any integer / unsigned operations incl. ||, &&. also if, while
 *   Max ops: 40
 *   Rating: 10
 */
unsigned float_i2f(int x) {
  unsigned sign;
  unsigned ax;
  unsigned exp;
  unsigned rem;
  unsigned res;

  if (!x) {
    return 0u;
  }
  sign = x & 0x80000000u;
  if (sign) {
    x = -x;
  }
  ax = x;
  exp = 158u;
  while (!(ax & 0x80000000u)) {
    ax = ax << 1;
    exp = exp - 1u;
  }
  rem = ax & 0xFFu;
  res = sign + (exp << 23) + ((ax >> 8) & 0x7FFFFFu);
  if (rem > 0x80u || (rem == 0x80u && (res & 1u))) {
    res = res + 1u;
  }
  return res;
}



// P18
/*
 * bitCount - return count of number of 1's in the binary representation of x
 *   Examples: bitCount(5) = 2, bitCount(7) = 3
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 40
 *   Rating: 10
 */
int bitCount(int x) {
  int m1 = 0x55 | (0x55 << 8);
  int m2 = 0x33 | (0x33 << 8);
  int m4 = 0x0F | (0x0F << 8);
  m1 = m1 | (m1 << 16);
  m2 = m2 | (m2 << 16);
  m4 = m4 | (m4 << 16);
  x = (x & m1) + ((x >> 1) & m1);
  x = (x & m2) + ((x >> 2) & m2);
  x = (x + (x >> 4)) & m4;
  x = x + (x >> 8);
  x = x + (x >> 16);
  return x & 0x3F;
}

// P19
/*
 * bitReverse - Reverse bits in an 32-bit integer
 *   Examples: bitReverse(0x80000004) = 0x20000001
 *             bitReverse(0x7FFFFFFF) = 0xFFFFFFFE
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 34
 *   Rating: 10
 */
int bitReverse(int x)
{
  int m16 = 0xFF | (0xFF << 8);
  int m8 = 0xFF | (0xFF << 16);
  int m4 = m8 ^ (m8 << 4);
  int m2 = m4 ^ (m4 << 2);
  int m1 = m2 ^ (m2 << 1);
  x = (x << 16) | ((x >> 16) & m16);
  x = ((x & m8) << 8) | ((x >> 8) & m8);
  x = ((x & m4) << 4) | ((x >> 4) & m4);
  x = ((x & m2) << 2) | ((x >> 2) & m2);
  x = ((x & m1) << 1) | ((x >> 1) & m1);
  return x;
}
