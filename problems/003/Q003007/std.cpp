#include <bits/stdc++.h>
using namespace std;
long long solve(int n)
{
    int v = n;
    long long prod = 1;
    for (int p = 2; p <= v / p; ++p)
    {
        if (v % p)
            continue;
        long long x = 1, s = 1;
        while (v % p == 0)
        {
            v /= p;
            x *= p;
            s += x * (x - x / p);
        }
        prod *= s;
    }
    if (v > 1)
        prod *= 1 + 1LL * v * (v - 1);
    return n * (1 + prod) / 2;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        int n;
        scanf("%d", &n);
        printf("%lld\n", solve(n));
    }
}
