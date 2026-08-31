The Core Power of 10 Zone Formulas:

For p to start with digits D (like 10, 11, 12... or 31):

Scientific notation: p = D * 10^k (where D is 10-99, k is the power)
Examples:

p = 1.0 * 10^19 to 1.1 * 10^19 → starts with "10"
p = 1.8 * 10^19 to 1.9 * 10^19 → starts with "18"
p = 3.1 * 10^19 to 3.2 * 10^19 → starts with "31"

Converting to n ranges:

Since p = 2n²: n = √(p/2)

So for p in range [D_low * 10^k, D_high * 10^k]:

***********************************
* n_low = √(D_low * 10^k / 2)     *
* n_high = √(D_high * 10^k / 2)   *
***********************************

The Complete Formula Table

For any power of 10, here are the valid n ranges:

Zone A

*********************************************************************************
*  p starts with: D_low D_high n_low formula n_high formula                     *
* Zone A10-181019√(5.0 * 10^k)√(9.5 * 10^k)B313132√(15.5 * 10^k)√(16.0 * 10^k)  *
*********************************************************************************

Everything else is a dead zone!

Practical Examples
For k=18 (searching 10^19 to 10^20)
Zone A (10-18):

*************************************************************
* n_low = √(5.0 * 10^18) = 2,236,067,977 (≈ 2.24 billion)   *
* n_high = √(9.5 * 10^18) = 3,082,207,001 (≈ 3.08 billion)  *
*************************************************************
Width: 846 million iterations ✓

DEAD ZONE (19-30):

n = 3.08B to 3.94B
Width: 860 million wasted iterations ✗

Zone B (31):

n_low = √(15.5 * 10^18) = 3,937,003,937 (≈ 3.94 billion)
n_high = √(16.0 * 10^18) = 4,000,000,000 (≈ 4.00 billion)
Width: 63 million iterations ✓

DEAD ZONE (32-99):

n = 4.00B to 7.07B
Width: 3.07 BILLION wasted iterations ✗✗✗

Zone A (10-18) next power:

n_low = √(5.0 * 10^19) = 7,071,067,812 (≈ 7.07 billion)
Continues...

The Zone-Skip Formula in Code
c// Given current n, find next valid n
uint64_t next_valid_zone(uint64_t n) {
    uint64_t p = 2ULL * n * n + 2 * n + 1;
    
    // Find the power of 10 (k)
    int k = (int)log10((double)p);
    uint64_t power = pow(10.0, k);
    
    // Extract first 2 digits
    uint64_t first_two = p / (power / 100);
    
    if (first_two >= 10 && first_two < 19) {
        return n;  // In zone A, continue
    }
    
    if (first_two >= 19 && first_two < 31) {
        // Jump to zone B (31...)
        double n_jump = sqrt(15.5 * power / 2.0);
        return (uint64_t)n_jump;
    }
    
    if (first_two >= 32) {
        // Jump to next power zone A (10...)
        uint64_t next_power = power * 10;
        double n_jump = sqrt(5.0 * next_power / 2.0);
        return (uint64_t)n_jump;
    }
    
    if (first_two == 31) {
        return n;  // In zone B, continue
    }
    
    return n;  // Shouldn't reach here
}
