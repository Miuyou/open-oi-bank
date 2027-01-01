#include <bits/stdc++.h>
using namespace std;
long long solve(int n)
{
    if (n == 1)
        return 1;
    int v = n, phi = n, t = 1;
    for (int p = 2; p <= v / p; ++p)
    {
        if (v % p)
            continue;
        phi -= phi / p;
        t *= 1 - p;
        while (v % p == 0)
            v /= p;
    }
    if (v > 1)
    {
        phi -= phi / v;
        t *= 1 - v;
    }
    return (2LL * n * n * phi + 1LL * n * t) / 6;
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
