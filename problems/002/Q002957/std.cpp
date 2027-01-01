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
int f[N], cnt[N];
int main()
{
    int n, p, t, l, r;
    scanf("%d%d%d%d%d", &n, &p, &t, &l, &r);
    int d = t ? inv(t, p) : 0, z = 0, j = 0;
    ll ans = 0;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        a = (a % p + p) % p;
        if (!a)
            z = i, a = 1;
        f[i] = 1LL * f[i - 1] * a % p;
        if (i < l)
            continue;
        ++cnt[f[i - l]];
        while (j <= i - l && (j < i - r || j < z))
            --cnt[f[j++]];
        if (t)
            ans += cnt[1LL * f[i] * d % p];
        else
            ans += j - max(0, i - r);
    }
    printf("%lld\n", ans);
}
