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
bool solve(ll a, ll b, ll m, ll &x, ll &d)
{
    a = (a % m + m) % m;
    b = (b % m + m) % m;
    ll y, g = exgcd(a, m, x, y);
    if (b % g)
        return false;
    d = m / g;
    x = (x * (b / g) % d + d) % d;
    return true;
}
const int N = 200005;
int a[N], g[N];
int main()
{
    int n, m, t;
    scanf("%d%d%d", &n, &m, &t);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    g[n + 1] = m;
    for (int i = n; i; --i)
        g[i] = gcd(g[i + 1], a[i]);
    if (t % g[1])
    {
        puts("-1");
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        ll x = 0, d = 0;
        solve(a[i], t, g[i + 1], x, d);
        printf("%lld%c", x, i == n ? '\n' : ' ');
        t = ((t - a[i] * x) % m + m) % m;
    }
}
