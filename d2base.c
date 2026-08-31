 /* latest-test.c       04-09-03
 * Updated        02.21.25, 11.14.24, 11.05.24
 *
 * ~/bin/d2b -> ./latest-test  (verified 2026-08-30; the "./latest"
 *   binary is an older build no source on disk reproduces)
 *
 * This file: ~/programming/c/conversion/d2base_dev/  --  d2base.c and
 *   latest-test.c are TOKEN-IDENTICAL (differ only in indentation).
 *
 * Program to convert argv[1] decimal char string to hex/binary string value
 * for display in hex and bin format.
 *
 * Today with GNU gmp library and others, this program would be just a trivial
 * program of about 10 lines of c code. This program is just a project I
 * started when I had a 486 computer and was working with strings and numbers
 * exploring different types of primes. This was just for "FUN" to try without
 * any math libs to help.
 ******************************************************************************
 *
 * At present correctly converts decimal strings to hex and bin values:
 *    ((2^128) * 980,936)-1, 0 to 334509816848491663369181920591295695516860415
 *
 * Note, this value is only limited by the largest string in mult_128.h file.
 *
 * The idea the program uses is the property (undefined behaviour) of C unsign-
 * ed integer 'wrap around' that occurs when  value exceeds the data type's bit
 * bit range.
 *
 * Using gcc's intrinsic __int128 data type we can convert numeric strings rep-
 * resenting values up to (2^128)-1 or:
 *             340282366920938463463374607431768211455 decimal
 *
 * When this value is exceeded 'wrap around' occurs in our 128 bit data type
 * variable and essentially now contains (N mod 2^128).
 *
 * This means that any value in  our 128-bit variable is correct for conversion
 * to hex/bin straight away if no 'wrap around' occured...
 *
 * If 'wrap around' occured the value in our 128 data type is still correct, we
 * just need to calc times wrap-around occured and prepend this to the convert-
 * ed value from our 128-bit variable; as the most significant digits lost from
 * wrap-around.
 ******************************************************************************
 *
 * How we calc the "most significant digits" (msd).
 *
 * Determining 'wrap around' is (N mod 2^128) for 128-bit data type. We can
 * say:
 *
 * Any positive whole number N that is [1,2...]*(2^128), is N % (2^128) == 0,
 * because N is a multiple of 2^128.

 * So if  we have value N mod (2^128) != 0, then N must be a value < 2^128, i.e.
 * a value between 2 consecutive multiples of 2^128.
 *
 *    (N-rem)/2^128 = msd, where:
 *
 *    N        = dec str converted to a decimal value
 *    rem      = value in unsigned 128 bit variable, rem = N % (2^128)
 *    msd      = msd of value > 2^128, (number of wraps)
 *
 ******************************************************************************
 *
 * EXAMPLE 1:
 *
 * N = 754567883928567
 * rem = N % 2^128 = 754567883928567 because 2^128 > N.
 * So (N-rem)/2^128 = 0/2^128 = 0, no wrap around.
 *
 * Because N is < 2^128, we can handle the conversion with unsigned __int128
 * data type, no wrap around occured so msp = 0. Our 128-bit variable 'rem'
 * is 754567883928567, only need to convert to hex/bin.  No need to run the
 * calc_msbyte() fuction to determine msd.
 ******************************************************************************
 *
 * EXAMPLE 2:
 *
 * N = 340282366920938463463374607431768211456. N-rem = N, because rem = 0. And
 * N/2^128 = 1, so msd = 1.
 *
 * Because 2^128 = 340282366920938463463374607431768211456  wrap around occured
 * exactly 1 time, msd = 1, our 128-bit variable rem = 0.
 *
 *    Dec; 340282366920938463463374607431768211456
 *    Hex: 0x0001 0000 0000 0000 0000 0000 0000 0000 0000
 *
 * Remember our 128-bit variable can hold (2^128)-1 which is:
 *
 *    340282366920938463463374607431768211455 which is:
 *
 *    Hex: 0xffff ffff ffff ffff ffff ffff ffff ffff

 *
 * Adding 1 to 340282366920938463463374607431768211455 = 2^128 and causes
 * wrap-around and our 128-bit variable rem = 0.
 * ****************************************************************************
 *
 * EXAMPLE 3:
 *
 * N = 12118353849865000925119349483064933744641
 * 2^128 = 340288366920938463463374607431768211456
 *
 * rem = N % 2^128 = decimal 208471007632154703901238222953046343681
 *                 = hex 0x9cd60e3cb048a2aedbaf313dc3c10001
 *
 * N - rem = 11909882842232846221218111260111887400960
 * msd = (N - rem)/2^128 = 35d or 23h
 *
 * Wrap around occured exactly 35 (hex 23) times, thats our msd so:
 *    dec: 12118353849865000925119349483064933744641
 *    is equal to:
 *
 *       hex: 0x0023 9cd6 0e3c b048 a2ae db8b aa4b 5400 0001
 *
 * We can confirm this with our formula; using all decimal values:
 *    N = (msp * 2^128) + rem  value in 128-bit variable
 *    N = 35 * (2^128) + 208471007632154703901238222953046343681
 *    N = 12118353849865000925119349483064933744641
 *
 ******************************************************************************
 *
 * Since we don't use a library  like gmp, boost, etc., we can't handle values
 * larger than 128 bits mathematically; at least not easily.
 *
 * We decide to use  strings to cmp with the string value N which we get right
 * away on the cmdln from user.
 *
 * mult_128.h defines mult_128 as an array of strings  representing decimal mul-
 * tiples of 2^128. All we have to do is cmp input string with mult_128 strings
 * until we find the first mult_128 string > input string.
 *
 * This was convenient although, confusing. Even though the value at this index
 * is greater than the value of N, it is correct for the msp because  the array 
 * indices start at zero. So when we find the 1st value > N, that index * 2^128 
 * is exactly the value @ the preceding index. 
 *
 * Look at the last example above. We see that string N is between mult_128[34]
 * and mult_128[35] values. And, value @ mult_128[34]+rem is N.
 ******************************************************************************
 *
 * Place mult_128.h in same directory as source or adjust bld/compile command
 * as needed.
 *
 * IDE   Visual Studio Code, Version: 1.76.0
 ******************************************************************************
 *
 * gcc version 13.3.1 20240913 (Red Hat 13.3.1-3) (GCC)
 *
 * // see makefile to be sure!
 * Build: 
 *    $> gcc -Wall -std=c99 -O3 -o latest latest-test.c
 *
 * memory test:
 *    $> valgrind --leak-check=full --show-leak-kinds=all -s
 *
 * Last source commit saved as d2base.c in ~/bin/src. Thur. 11.14.2024
 *
 * Exec. 'latest' is linked as d2b from ~/bin
 */

// If no spc after this define, mult_ 128.h is not included???
#define _GNU_SOURCE

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <inttypes.h>
#include <stdalign.h>

// defines mult_128 and bin_str arrays.
#include "mult_128.h"  

#define MUL       10
#define MAXSTR    45
#define MAX_NDX   983035	// max mult_128.h index

typedef unsigned __int128 u128;

// func prototypes
void conv2base(u128, uint8_t);
void prependStr(uint32_t*);
static void calc_msbyte(char*, uint32_t*);

int main(int argc, char** argv) {

   if(argc != 2) exit(1);

   char* inStr = argv[1];

   // mult_128 array is defined in mult_128.h file.

   /* strverscmp() not only checks if inStr has  too many digits, it also com-
    * pares inStr to the  largest string in mult_128[] array left to right. If
    * any  decimal char in inStr is larger than the corresponding decimal char
    * in mult_128 it returns inStr as greater than, correctly handling case of
    * both strings with equal number of digits.
    */
  
   if(strverscmp(mult_128[MAX_NDX], inStr) <= 0) {

      puts("\nInput value exceeds current max value allowed!!!");
      puts("Exiting with error code 2\n");
      exit(2);
   }

//////////////////////////////   Str ==> Dec   ////////////////////////////////
   
   // Not incld. null, max allowed 45...
   size_t max_allowed = 46;
   uint8_t len = strnlen(inStr, max_allowed);
   alignas(16) u128 accu = 0;      

   // len should never be near 255...MAXSTR is 45
   for(uint8_t i = 0; i < len; i++) {
      
      // Conv.  inStr chars to unsigned integer values 0 to 9.
      if(isdigit((unsigned char)inStr[i])) 
         accu = (inStr[i] - '0') + (accu * MUL);
   }

   // No dec conversion, just print input string straight away.
   printf("\nDec: %s", inStr);

/////////////////////////////   Dec ==> Hex/Bin   /////////////////////////////

   uint8_t shft = 4;
   uint32_t msbyte = 0;  // msbyte == most significant byte.
	uint32_t* msbytePtr = &msbyte;

   printf("\n\nHex: 0x");
 
   // strverscmp() rets <, ==, > zero when param(1) is <, ==, > param(2).
   if(strverscmp(inStr, mult_128[0]) < 0) {

       // THE EVIL GOTO label... OOOOOOOOOooooooWaaaaaaaHAHAHAHAHAHAHAHA!
       goto lessThan128bits;

       /* Skip calc_msbyte, value < 2^128, no wrap-around, just do conversion.
        * mult_128 array is def'd in mult_128.h.
        */
    }
    
    // Calc most significant byte/bits for values >= 2^128...
    calc_msbyte(inStr, msbytePtr);
 
    // Conv. hex
    conv2base(*msbytePtr,shft);

lessThan128bits:
    conv2base(accu, shft);
 
    // Conv. bin
    prependStr(msbytePtr);
    
    shft = 1;
    conv2base(accu, shft);
  
    puts("\n\n");
    return 0;
}

/* Cmps instr to multiples of 2^128 from array def'd in mult_128.h
 * Sets msbytePtr to number eq to times ullong wrap around occured. 
 * (*msbytePtr)*(2^128) gives value of bits 128 up to 256.
 */
static void calc_msbyte(char* instr, uint32_t* msbytePtr) {

   // used as index to array...
   size_t i = 1;
   int8_t len = strnlen(instr, MAXSTR);

   if( len == 45)
      // values gt 44 digits, start at index i in mult_128.h 
      i = 293873;

   /* Loop to first value of mult_128[i] > instr. i = msbyte value
    * we want, which is the number or wraparounds that have occured.
    */
   while(i <= MAX_NDX) {

      // Uses strverscmp(), what a useful function! 
      if(strverscmp(mult_128[i], instr) > 0) {
         *msbytePtr = i;
         return;
      }
      i += 1;
   }
}

void prependStr(uint32_t* msbytePtr) {

    /* Calc binary high and low nibbles of the most significant  bytes
     * of values > 16 bytes.
     *
     * Uses bin_str array def'd in mult_128.h to print str convesion of
     * this calc. 
     */
    printf("\n\nBin: ");    // Prepend to output string.

    // Isolates low nibble of byte 19 which is current MAX_NDX...
    printf("0b%s ", bin_str[((*msbytePtr)>>16)&0xffff]);

    // Mask to isolate nibbles in byte 18 and 17...
    uint16_t mask = 0xf000;

    /* Uses an 16 bit mask to bitwise & with the value passed in the
     * 'msbytPtr' parameter.
     * 
     * mask is initialized to hex 0xf000. mask is shifted right 4 bits on 
     * each iter in 'for' loop to isolate  successively the lower signifi-
     * cant 4 nibbles from the most significant 2 bytes.
     */
      for(int8_t i = 3; i >= 0; i--) {

          printf("%s ", bin_str[(*msbytePtr & mask) >> (i*4)]);
          mask >>= 4;
      }

   return;
}

/* Converts the 128-bit val in var 'rem' to hex/bin (on seperate calls to
 * prependStr()/conv2base()). Hex or bin conversion is determined by val
 * in function parameter 'shft'.
 *
 * Also determines leading zeros and space format.
 */
void conv2base(u128 dec_val, uint8_t shft) {
 
    /* multiplies base by 2 or 16 (determined by shft parameter)
     * until base is > dec_val, and cnts iterations. Which gives number
     * of digits to print after leading 0's, if any.
     */
    alignas(16) u128 base = 1; // initial value to be shifted
    size_t cnt = 1;
 
    // do hex conversion first...
    while(base < dec_val) {
 
        /* Ensure we get our max value up to/incld ((2^128)-1) for binary
         * or (16^32)-1) for hex.
         */
        base = base << shft;
        cnt++;
       
       if(shft == 4 && cnt == 32)    // Max hex digits in 128 bit value...
           break;
 
       if (cnt == 128)   // Max bin digit check...        
           break;
    }
 
    uint8_t zeros;
    if(shft == 4)        // calc and output leading zeros/spcs
        zeros = 32 - cnt;
    else
        zeros = 128 - cnt;
 
    // i must be int because zeros could be 128d and overflow unsigned.
    for(size_t i = 1; i <= zeros; i++) {
 
        printf("%c", '0');
        if(!(i%4))
           printf(" ");
    }
 
    /* Divide dec_val  by 2 or 16 and print, each bin/hex quotient  with
     * space after each 4 digits. This while blk prints the actual value
     * following the leading 0's printed from the above for{} blk
     */
    while(base >= 1) {
 
        uint8_t quot = dec_val / base ;
        printf("%x", quot);
        cnt--;
  
        if(cnt % 4 == 0)     // 4 digit spacing
            printf(" ");
  
        dec_val = dec_val - (base * quot);
  
        // divide 2 or 16...
        base = base >> shft; // divide 2 or 16, depends on shft val. ...
    }
}
