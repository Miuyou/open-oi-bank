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
    int n, q;
    cin >> n >> q;
    Basis t;
    for (int i = 1; i <= n; ++i)
    {
        LL x;
        scanf("%lld", &x);
        t.insert(x);
    }
    while (q--)
    {
        LL x;
        scanf("%lld", &x);
        LL y = x;
        for (int i = 59; i >= 0; --i)
            y = max(y, y ^ t.b[i]);
        printf("%lld %lld\n", t.reduce(x), y);
    }
}
