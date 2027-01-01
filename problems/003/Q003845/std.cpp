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
LL v[60];
int m;
LL count_le(LL x)
{
    if (x < 0)
        return 0;
    LL now = 0, k = 0;
    for (int i = m - 1; i >= 0; --i)
    {
        if ((now ^ v[i]) <= x)
        {
            k |= 1LL << i;
            now ^= v[i];
        }
    }
    return k + 1;
}
int main()
{
    const int mod = 1000000007;
    int n, q;
    cin >> n >> q;
    Basis t;
    for (int i = 1; i <= n; ++i)
    {
        LL x;
        scanf("%lld", &x);
        t.insert(x);
    }
    m = sorted_basis(t, v);
    LL cnt = 1;
    for (int i = m; i < n; ++i)
        cnt = cnt * 2 % mod;
    while (q--)
    {
        LL l, r;
        scanf("%lld%lld", &l, &r);
        printf("%lld\n", (count_le(r) - count_le(l - 1)) % mod * cnt % mod);
    }
}
