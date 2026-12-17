#ifndef NUMBERTHEORY_H
#define NUMBERTHEORY_H

#include <stdbool.h>

/*
 * GCD
 * Purpose : Greatest common divisor of a and b (Euclidean algorithm).
 * Params  : a, b - non-negative numbers, 0 <= a, b <= 10^18.
 * Returns : the GCD as long long. GCD(0, 0) returns 0.
 *           Returns -1 if a or b is negative or above 10^18.
 */
long long GCD(long long a, long long b);

/*
 * isPrime
 * Purpose : Tests whether n is a prime number.
 * Params  : n - the number to test, 0 <= n <= 10^12.
 * Returns : true if n is prime, otherwise false.
 *           Any n < 2 (including negatives) and any n > 10^12 returns false.
 */
bool isPrime(long long n);

/*
 * nPr
 * Purpose : Number of permutations of r items chosen from n items.
 * Params  : n, r - integers with 0 <= r <= n <= 20.
 * Returns : n! / (n-r)! as long long.
 *           Returns 0 if r > n.
 *           Returns -1 if n or r is negative, or n > 20.
 */
long long nPr(int n, int r);

/*
 * nCr
 * Purpose : Number of combinations of r items chosen from n items.
 * Params  : n, r - integers with 0 <= r <= n <= 60.
 * Returns : n! / (r! (n-r)!) as long long.
 *           Returns 0 if r > n.
 *           Returns -1 if n or r is negative, or n > 60.
 */
long long nCr(int n, int r);

#endif /* NUMBERTHEORY_H */
