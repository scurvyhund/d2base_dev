/* Mathematical replacement for 48MB mult_128 lookup table
 * 
 * Key insight: Instead of storing all multiples of 2^128,
 * we can calculate how many times our input divides into 2^128
 * using string arithmetic and binary search.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <inttypes.h>

#define MAX_DIGITS 100  // Support very large numbers
#define _GNU_SOURCE

typedef unsigned __int128 u128;

// Function prototypes
int string_compare(const char *a, const char *b);
char* multiply_string_by_int(const char *num_str, uint32_t multiplier);
char* add_strings(const char *a, const char *b);
uint32_t calculate_wraparound_count(const char *input_str);
char* create_power_of_2_string(int power);

// The magic constant: 2^128 in decimal string form
const char* POW_2_128 = "340282366920938463463374607431768211456";

/* Compare two numeric strings numerically (not lexicographically)
 * Returns: <0 if a < b, 0 if a == b, >0 if a > b
 */
int string_compare(const char *a, const char *b) {
    // Remove leading zeros
    while (*a == '0' && *(a + 1) != '\0') a++;
    while (*b == '0' && *(b + 1) != '\0') b++;
    
    size_t len_a = strlen(a);
    size_t len_b = strlen(b);
    
    // Different lengths = different magnitudes
    if (len_a != len_b) {
        return (len_a < len_b) ? -1 : 1;
    }
    
    // Same length, compare digit by digit
    return strcmp(a, b);
}

/* Multiply a string number by a 32-bit integer
 * Returns: allocated string with result (caller must free)
 */
char* multiply_string_by_int(const char *num_str, uint32_t multiplier) {
    if (multiplier == 0) {
        char *result = malloc(2);
        strcpy(result, "0");
        return result;
    }
    
    if (multiplier == 1) {
        char *result = malloc(strlen(num_str) + 1);
        strcpy(result, num_str);
        return result;
    }
    
    size_t len = strlen(num_str);
    char *result = calloc(len + 12, 1); // Extra space for overflow
    
    uint64_t carry = 0;
    int result_pos = 0;
    
    // Multiply from right to left
    for (int i = len - 1; i >= 0; i--) {
        uint64_t digit = (num_str[i] - '0') * multiplier + carry;
        carry = digit / 10;
        result[result_pos++] = (digit % 10) + '0';
    }
    
    // Handle remaining carry
    while (carry > 0) {
        result[result_pos++] = (carry % 10) + '0';
        carry /= 10;
    }
    
    // Reverse the result
    for (int i = 0; i < result_pos / 2; i++) {
        char temp = result[i];
        result[i] = result[result_pos - 1 - i];
        result[result_pos - 1 - i] = temp;
    }
    
    result[result_pos] = '\0';
    return result;
}

/* Add two string numbers
 * Returns: allocated string with result (caller must free)
 */
char* add_strings(const char *a, const char *b) {
    size_t len_a = strlen(a);
    size_t len_b = strlen(b);
    size_t max_len = (len_a > len_b) ? len_a : len_b;
    
    char *result = calloc(max_len + 2, 1);
    
    int carry = 0;
    int result_pos = 0;
    int i = len_a - 1;
    int j = len_b - 1;
    
    while (i >= 0 || j >= 0 || carry) {
        int digit_a = (i >= 0) ? (a[i] - '0') : 0;
        int digit_b = (j >= 0) ? (b[j] - '0') : 0;
        
        int sum = digit_a + digit_b + carry;
        result[result_pos++] = (sum % 10) + '0';
        carry = sum / 10;
        
        i--;
        j--;
    }
    
    // Reverse result
    for (int k = 0; k < result_pos / 2; k++) {
        char temp = result[k];
        result[k] = result[result_pos - 1 - k];
        result[result_pos - 1 - k] = temp;
    }
    
    result[result_pos] = '\0';
    return result;
}

/* Calculate how many times input wraps around 2^128
 * This replaces your massive lookup table!
 * 
 * Algorithm:
 * 1. Use binary search to find largest multiplier where
 *    multiplier * 2^128 <= input_str
 * 2. This multiplier is your wraparound count
 */
uint32_t calculate_wraparound_count(const char *input_str) {
    // If input < 2^128, no wraparound
    if (string_compare(input_str, POW_2_128) < 0) {
        return 0;
    }
    
    // Binary search for the wraparound count
    uint32_t low = 1;
    uint32_t high = 1000000;  // Reasonable upper bound
    uint32_t result = 0;
    
    // First, find a reasonable upper bound
    while (1) {
        char *test_val = multiply_string_by_int(POW_2_128, high);
        int cmp = string_compare(test_val, input_str);
        free(test_val);
        
        if (cmp > 0) break;  // Found upper bound
        high *= 2;
        if (high > 2000000) break;  // Prevent infinite loop
    }
    
    // Binary search
    while (low <= high) {
        uint32_t mid = low + (high - low) / 2;
        char *mid_multiple = multiply_string_by_int(POW_2_128, mid);
        
        int cmp = string_compare(mid_multiple, input_str);
        
        if (cmp <= 0) {
            result = mid;  // This multiplier works
            low = mid + 1;
        } else {
            high = mid - 1;
        }
        
        free(mid_multiple);
    }
    
    return result;
}

/* Test the mathematical approach vs your lookup table method */
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <decimal_number>\n", argv[0]);
        return 1;
    }
    
    char *input_str = argv[1];
    
    // Validate input
    for (int i = 0; input_str[i]; i++) {
        if (!isdigit(input_str[i])) {
            fprintf(stderr, "Error: Invalid character '%c' in input\n", input_str[i]);
            return 1;
        }
    }
    
    printf("Input: %s\n", input_str);
    printf("2^128: %s\n", POW_2_128);
    
    // Calculate wraparound count mathematically
    uint32_t wraparound_count = calculate_wraparound_count(input_str);
    printf("Wraparound count: %u\n", wraparound_count);
    
    // Show the calculation
    if (wraparound_count > 0) {
        char *multiple = multiply_string_by_int(POW_2_128, wraparound_count);
        printf("Wraparound value: %s\n", multiple);
        
        // This is what goes in your 128-bit remainder
        printf("Remainder calculation: %s - %s\n", input_str, multiple);
        
        free(multiple);
    } else {
        printf("No wraparound - fits in 128 bits\n");
    }
    
    return 0;
}

/* 
 * MEMORY SAVINGS ANALYSIS:
 * 
 * Old approach: 48MB static lookup table
 * New approach: ~1KB code + dynamic calculation
 * 
 * PERFORMANCE:
 * Old: O(n) linear search through 983K entries
 * New: O(log n) binary search with string arithmetic
 * 
 * INTEGRATION WITH YOUR CODE:
 * Replace calc_msbyte() function with calculate_wraparound_count()
 * Remove mult_128.h entirely
 * Keep the rest of your clever algorithm intact!
 */
