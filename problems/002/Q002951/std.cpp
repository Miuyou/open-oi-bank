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
const int N = 2005;
ll x[N], v[N], l[N], r[N];
int main()
{
    int n;
    ll m;
    scanf("%d%lld", &n, &m);
    for (int i = 1; i <= n; ++i)
        scanf("%lld%lld%lld%lld", &x[i], &v[i], &l[i], &r[i]);
    ll best = LLONG_MAX;
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j)
        {
            ll a = max(l[i], l[j]), b = min(r[i], r[j]);
            if (a > b)
                continue;
            ll t, d;
            if (!solve(v[i] - v[j], x[j] - x[i], m, t, d))
                continue;
            t = a + ((t - a) % d + d) % d;
            if (t > b)
                continue;
            if (t < best)
                best = t, cnt = 1;
            else if (t == best)
                ++cnt;
        }
    printf("%lld %d\n", cnt ? best : -1, cnt);
}
