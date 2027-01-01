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
int a[N], b[N];
map<pair<int, int>, vector<int>> pos;
int main()
{
    int n, m;
    ll t;
    scanf("%d%d%lld", &n, &m, &t);
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    for (int i = 0; i < m; ++i)
        scanf("%d", &b[i]);
    int g = gcd(n, m), h = m / g;
    ll u = h == 1 ? 0 : inv(n / g, h);
    for (int j = 0; j < m; ++j)
        pos[{b[(t + j) % m], j % g}].push_back(j / g * u % h);
    for (auto &[key, v] : pos)
        sort(v.begin(), v.end());
    ll ans = LLONG_MAX;
    for (int i = 0; i < n; ++i)
    {
        auto it = pos.find({a[(t + i) % n], i % g});
        if (it == pos.end())
            continue;
        const auto &v = it->second;
        int z = i / g * u % h;
        auto p = lower_bound(v.begin(), v.end(), z);
        int k = p == v.end() ? v[0] - z + h : *p - z;
        ans = min(ans, t + i + 1LL * k * n);
    }
    printf("%lld\n", ans == LLONG_MAX ? -1 : ans);
}
