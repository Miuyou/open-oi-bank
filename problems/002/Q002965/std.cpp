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
const int N = 500005, M = 1000005;
char s[N];
int z[N], cnt[M];
int main()
{
    int n, m, t;
    scanf("%d%d%d%s", &n, &m, &t, s + 1);
    int a = 0, b = 0, v = m;
    while (v % 2 == 0)
        v /= 2, ++a;
    while (v % 5 == 0)
        v /= 5, ++b;
    int h = max(1, max(a, b)), c = m / v;
    ll d = v == 1 ? 0 : inv(10, v), pw = 1 % v, p = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        p = (p * 10 + s[i] - '0') % m;
        pw = pw * d % v;
        z[i] = p * pw % v;
        if (i >= h)
        {
            ++cnt[z[i - h]];
            if ((p - t) % c == 0)
                ans += cnt[((p - t) % v + v) % v * pw % v];
        }
        ll x = 0, w = 1;
        for (int k = 1; k < h && k <= i; ++k)
        {
            x = (x + (s[i - k + 1] - '0') * w) % m;
            if (x == t)
                ++ans;
            w = w * 10 % m;
        }
    }
    printf("%lld\n", ans);
}
