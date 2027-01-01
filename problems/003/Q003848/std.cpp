#include <bits/stdc++.h>
using namespace std;
using LL = long long;
struct Basis
{
    LL b[60]{};
    int r = 0;
    LL reduce(LL x) const
    {
        for (int i = 59; i >= 0; --i)
            if (x >> i & 1)
                x ^= b[i];
        return x;
    }
    bool insert(LL x)
    {
        x = reduce(x);
        if (!x)
            return false;
        b[63 - __builtin_clzll(x)] = x;
        ++r;
        return true;
    }
};
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    Basis a, b, c;
    for (int i = 1; i <= n + m; ++i)
    {
        LL x;
        scanf("%lld", &x);
        if (i <= n)
            a.insert(x);
        else
            b.insert(x);
        c.insert(x);
    }
    LL cnt = 1LL << (a.r + b.r - c.r);
    while (q--)
    {
        LL x, y;
        scanf("%lld%lld", &x, &y);
        printf("%lld\n", c.reduce(x ^ y) ? 0LL : cnt);
    }
}
