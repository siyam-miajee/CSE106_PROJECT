#include "numberTheory.h"

#define GCD_MAX 1000000000000000000LL
#define PRIME_MAX 1000000000000LL

/*NAME: Md. Siyam Miajee
STUDENT_ID "2026-2-60-081"*/

long long GCD(long long a, long long b)
{
    if (a < 0 || b < 0 || a > GCD_MAX || b > GCD_MAX)
        return -1;

    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}
/*NAME: Md. Siyam Miajee
STUDENT_ID "2026-2-60-081"*/

bool isPrime(long long n)

{
    if (n < 2 || n > PRIME_MAX)
        return false;
    if (n < 4)
        return true;
    if (n % 2 == 0 || n % 3 == 0)
        return false;

    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }
    return true;
}
/*NAME: Md. Siyam Miajee
STUDENT_ID "2026-2-60-081"*/

long long nPr(int n, int r)
{
    if (n < 0 || r < 0 || n > 20)
        return -1;
    if (r > n)
        return 0;
    long long result = 1;
    for (int i = 0; i < r; i++)
        result *= (long long)(n - i);
    return result;
}
/*NAME: Md. Siyam Miajee
STUDENT_ID "2026-2-60-081"*/

long long nCr(int n, int r)
{
    if (n < 0 || r < 0 || n > 60)
        return -1;
    if (r > n)
        return 0;

    int k = (r < n - r) ? r : n - r;

    long long result = 1;
    for (int i = 0; i < k; i++)
        result = result * (long long)(n - i) / (long long)(i + 1);
    return result;
}
