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
    LL cnt = 1;
    for (int i = t.r; i < n; ++i)
        cnt = cnt * 2 % mod;
    while (q--)
    {
        LL x;
        scanf("%lld", &x);
        if (t.reduce(x))
            puts("0");
        else
            printf("%lld\n", (cnt - (x == 0) + mod) % mod);
    }
}
