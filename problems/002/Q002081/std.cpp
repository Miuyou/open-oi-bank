#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Block
{
    ll p, s;
} f[65];
ll lim;
ll mul(ll x, ll y)
{
    if (!x || !y)
        return 0;
    if (x > lim / y)
        return lim + 1;
    return x * y;
}
Block join(Block x, Block y)
{
    return {mul(x.p, y.p), min(lim + 1, x.s + mul(x.p, y.s))};
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll n, b, a, t;
        scanf("%lld%lld%lld%lld", &n, &b, &a, &t);
        if (!b)
        {
            printf("%lld 0\n", n);
            continue;
        }
        lim = t / b;
        f[0] = {min(a, lim + 1), 1};
        int h = 0;
        while ((1LL << (h + 1)) <= n)
        {
            f[h + 1] = join(f[h], f[h]);
            ++h;
        }
        ll k = 0;
        Block cur = {1, 0};
        for (int j = h; j >= 0; --j)
        {
            if (k + (1LL << j) > n)
                continue;
            Block v = join(cur, f[j]);
            if (v.s <= lim)
                cur = v, k += 1LL << j;
        }
        printf("%lld %lld\n", k, cur.s * b);
    }
}
