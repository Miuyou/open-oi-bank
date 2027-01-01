#include <bits/stdc++.h>
using namespace std;
long long leftSize(long long n)
{
    if (n <= 1)
        return 0;
    long long p = 1LL << (62 - __builtin_clzll(n));
    return p - 1 + min(p, n - (2 * p - 1));
}
long long page(long long n, long long x)
{
    long long ans = 0;
    int h = 63 - __builtin_clzll(x);
    for (int i = h - 1; i >= 0; --i)
    {
        long long l = leftSize(n);
        if (x >> i & 1)
        {
            ans += l + 1;
            n -= l + 1;
        }
        else
            n = l;
    }
    return ans + leftSize(n) + 1;
}
long long label(long long n, long long k)
{
    long long x = 1;
    while (true)
    {
        long long l = leftSize(n);
        if (k == l + 1)
            return x;
        if (k <= l)
        {
            n = l;
            x *= 2;
        }
        else
        {
            n -= l + 1;
            k -= l + 1;
            x = x * 2 + 1;
        }
    }
}
int main()
{
    long long n;
    int q;
    cin >> n >> q;
    while (q--)
    {
        int t;
        long long x;
        scanf("%d%lld", &t, &x);
        printf("%lld\n", t == 1 ? page(n, x) : label(n, x));
    }
}
