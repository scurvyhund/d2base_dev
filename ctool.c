/* mult128tool.c
 *
 * This is just a quick tool that calcs how many multiples of 2^128 lie
 * between values in mult_128.h header based on chrs (digits) in the 
 * string.
 *
 * Only works if mult_128.h exists in pwd.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mult_128.h>

int main(void) {
	
	int cnt = 0;

	// Number if 2^128 multiples in mult_128.h...
	int a = sizeof(mult_128)/sizeof(mult_128[0]); 
	int digits = sizeof(mult_128[0]);

	puts("\nNumber of mult_128 array[strings] based on digits in string:");

	while(a--) {

		cnt++;

		/* count values until the first chr digit == '9'. This is 
		 * the jmp from values with x digits to x-1 digits.
		 */
		if((mult_128[a][0] == '9')&&(mult_128[a+1][0] == '1')) {
			printf("\n%d digits:\n\t%d\n", --digits, cnt);
			cnt = 0;
		}	
		
		/* The higest value in 39 digits doesn't start with a '9' so
		 * this accounts for the 27 values with 40 digits. This can't
		 * happen for values with more than 39 digits. 
		 */	
		if((mult_128[a][0] == '6')&&(mult_128[a+1][0] == '1')) 
			printf("\n27 digits:\n\t%d\n", cnt);
	}
	puts("\n");

	return 0; 
}
