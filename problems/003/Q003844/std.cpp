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
int sorted_basis(Basis &t, LL v[])
{
    int m = 0;
    for (int i = 0; i < 60; ++i)
    {
        if (!t.b[i])
            continue;
        for (int j = 0; j < i; ++j)
            if (t.b[i] >> j & 1)
                t.b[i] ^= t.b[j];
        v[m++] = t.b[i];
    }
    return m;
}
int main()
{
    int n, q;
    cin >> n >> q;
    Basis t;
    for (int i = 1; i <= n; ++i)
    {
        LL x;
        scanf("%lld", &x);
        t.insert(x);
    }
    LL v[60];
    int r = sorted_basis(t, v);
    while (q--)
    {
        LL k;
        scanf("%lld", &k);
        if (r < n)
            --k;
        if (k >= (1LL << r))
        {
            puts("-1");
            continue;
        }
        LL ans = 0;
        for (int i = 0; i < r; ++i)
            if (k >> i & 1)
                ans ^= v[i];
        printf("%lld\n", ans);
    }
}
