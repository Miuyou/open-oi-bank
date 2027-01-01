#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long p)
{
    long long v = 1;
    while (b)
    {
        if (b & 1)
            v = v * a % p;
        a = a * a % p;
        b >>= 1;
    }
    return v;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long n, m, p, w, d = 1;
        scanf("%lld%lld%lld%lld", &n, &m, &p, &w);
        while (d < n + m - 1)
            d <<= 1;
        printf("%lld ", d);
        if ((p - 1) % d)
            puts("LENGTH");
        else if (power(w, d, p) != 1 || (d > 1 && power(w, d / 2, p) == 1))
            puts("ROOT");
        else
            puts("OK");
    }
}
