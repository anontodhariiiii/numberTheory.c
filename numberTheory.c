#include "numberTheory.h"

#define GCD_MAX   1000000000000000000LL   /* 10^18 */
#define PRIME_MAX 1000000000000LL         /* 10^12 */
#define NPR_MAX   20
#define NCR_MAX   60

/* 1. Greatest Common Divisor (iterative Euclidean algorithm) */
long long GCD(long long a, long long b)
{
    long long temp;

    if (a < 0 || b < 0 || a > GCD_MAX || b > GCD_MAX)
    {
        return -1;
    }

    while (b != 0)
    {
        temp = b;
        b = a % b;
        a = temp;
    }

    return a;
}

/* 2. Prime check (trial division up to the square root) */
bool isPrime(long long n)
{
    long long i;

    if (n < 2 || n > PRIME_MAX)
    {
        return false;
    }
    if (n < 4)              /* 2 and 3 are prime */
    {
        return true;
    }
    if (n % 2 == 0 || n % 3 == 0)
    {
        return false;
    }

    /* every prime above 3 has the form 6k-1 or 6k+1, so test only those.
       i <= n / i is the same as i * i <= n but cannot overflow. */
    for (i = 5; i <= n / i; i += 6)
    {
        if (n % i == 0 || n % (i + 2) == 0)
        {
            return false;
        }
    }

    return true;
}

/* 3. Permutations: n * (n-1) * ... * (n-r+1) */
long long nPr(int n, int r)
{
    long long result = 1;
    int i;

    if (n < 0 || r < 0 || n > NPR_MAX)
    {
        return -1;
    }
    if (r > n)
    {
        return 0;
    }

    for (i = 0; i < r; i++)
    {
        result *= (n - i);
    }

    return result;
}

/* 4. Combinations, built up one step at a time */
long long nCr(int n, int r)
{
    long long result = 1;
    int i;

    if (n < 0 || r < 0 || n > NCR_MAX)
    {
        return -1;
    }
    if (r > n)
    {
        return 0;
    }

    /* C(n, r) = C(n, n-r), so use the smaller one to keep numbers small */
    if (r > n - r)
    {
        r = n - r;
    }

    /* After step i, result = C(n-r+i, i), which is always a whole number,
       so the division is exact and the value never grows more than needed. */
    for (i = 1; i <= r; i++)
    {
        result = result * (n - r + i) / i;
    }

    return result;
}
