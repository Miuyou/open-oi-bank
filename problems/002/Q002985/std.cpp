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
bool join(ll &r, ll &p, ll a, ll m)
{
    ll x, y, g = exgcd(p % m, m, x, y);
    ll b = (a - r) % m, d = m / g;
    if (b % g)
        return false;
    ll k = (x * (b / g) % d + d) % d;
    r += p * k;
    p *= d;
    return true;
}
const int N = 200005;
ll t[N];
int main()
{
    ll n, m, x, y;
    int k;
    scanf("%lld%lld%d", &n, &m, &k);
    scanf("%lld%lld", &x, &y);
    for (int i = 2; i <= k; ++i)
    {
        ll a, b, p = n;
        scanf("%lld%lld", &a, &b);
        t[i] = (a - x + n) % n;
        if (!join(t[i], p, (b - y + m) % m, m))
        {
            puts("-1 0");
            return 0;
        }
    }
    sort(t + 1, t + k + 1);
    ll p = n / gcd(n, m) * m, best = 0;
    t[k + 1] = p;
    int cnt = 0;
    for (int i = 1; i <= k; ++i)
    {
        ll d = t[i + 1] - t[i];
        if (d > best)
            best = d, cnt = 1;
        else if (d == best)
            ++cnt;
    }
    printf("%lld %d\n", p - best, cnt);
}
