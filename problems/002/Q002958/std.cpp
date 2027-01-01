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
int a[N], f[N], b[N];
int main()
{
    int n, p;
    scanf("%d%d", &n, &p);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        a[i] %= p;
        f[i] = a[i] ? 1LL * f[i - 1] * a[i] % p : f[i - 1];
    }
    ll cur = inv(f[n], p);
    for (int i = n; i; --i)
        if (a[i])
        {
            b[i] = cur * f[i - 1] % p;
            cur = cur * a[i] % p;
        }
    ll s = 0, t = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans = (ans + (i * s % p - t + p) % p * b[i]) % p;
        s = (s + a[i]) % p;
        t = (t + 1LL * i * a[i]) % p;
    }
    printf("%lld\n", ans);
}
