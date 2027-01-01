#include <bits/stdc++.h>
using namespace std;
using LL = long long;
struct Basis
{
    LL b[60]{};
    bool insert(LL x)
    {
        for (int i = 59; i >= 0; --i)
        {
            if (!(x >> i & 1))
                continue;
            if (!b[i])
            {
                b[i] = x;
                return true;
            }
            x ^= b[i];
        }
        return false;
    }
    LL query(LL x) const
    {
        for (int i = 59; i >= 0; --i)
            x = max(x, x ^ b[i]);
        return x;
    }
};
int main()
{
    int n, q;
    LL a;
    cin >> n >> q >> a;
    Basis t;
    for (int i = 2; i <= n; ++i)
    {
        LL x;
        scanf("%lld", &x);
        t.insert(x ^ a);
    }
    while (q--)
    {
        LL x;
        int b;
        scanf("%lld%d", &x, &b);
        printf("%lld\n", t.query(b ? x ^ a : x));
    }
}
