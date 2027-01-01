#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll exgcd(ll a, ll b, ll &x, ll &y)
{
    if (!b)
    {
        x = 1;
        y = 0;
        return a;
    }
    ll g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}
ll inv(ll a, ll m)
{
    ll x, y;
    a = (a % m + m) % m;
    if (exgcd(a, m, x, y) != 1)
        return -1;
    return (x % m + m) % m;
}
const int N = 1000005;
int a[N], f[N], g[N], z[N];
int main()
{
    int n, p, q;
    scanf("%d%d%d", &n, &p, &q);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        a[i] = (a[i] % p + p) % p;
        z[i] = z[i - 1] + (a[i] == 0);
        if (!a[i])
            a[i] = 1;
        f[i] = 1LL * f[i - 1] * a[i] % p;
    }
    g[n] = inv(f[n], p);
    for (int i = n; i; --i)
        g[i - 1] = 1LL * g[i] * a[i] % p;
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        if (z[r] != z[l - 1])
            puts("0");
        else
            printf("%lld\n", 1LL * f[r] * g[l - 1] % p);
    }
}
