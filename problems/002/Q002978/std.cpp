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
const int N = 200005;
map<int, int> pos;
ll a[N];
int main()
{
    int n, m, q, tot = 0;
    scanf("%d%d%d", &n, &m, &q);
    int g = gcd(n, m), h = m / g;
    ll u = h == 1 ? 0 : inv(n / g, h);
    for (int i = 0; i < n; ++i)
    {
        int x;
        scanf("%d", &x);
        pos[x] = i;
    }
    for (int j = 0; j < m; ++j)
    {
        int x;
        scanf("%d", &x);
        auto it = pos.find(x);
        if (it == pos.end())
            continue;
        int i = it->second;
        if ((j - i) % g)
            continue;
        ll k = ((j - i) / g * u % h + h) % h;
        a[++tot] = i + n * k;
    }
    sort(a + 1, a + tot + 1);
    while (q--)
    {
        int k;
        scanf("%d", &k);
        if (!tot)
            puts("-1");
        else
            printf("%lld\n", 1LL * ((k - 1) / tot) * n * h + a[(k - 1) % tot + 1]);
    }
}
