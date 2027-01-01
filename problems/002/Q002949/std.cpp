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
int a[N];
int main()
{
    int n, m, t;
    scanf("%d%d%d", &n, &m, &t);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    ll s = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        s = (s + 1LL * a[i] * x) % m;
    }
    ll ans = LLONG_MAX;
    int pos = 0;
    for (int i = 1; i <= n; ++i)
    {
        ll k, d;
        if (!solve(a[i], t - s, m, k, d))
            continue;
        if (!k)
            k = d;
        if (k < ans)
            ans = k, pos = i;
    }
    if (!pos)
        puts("-1");
    else
        printf("%lld %d\n", ans, pos);
}
