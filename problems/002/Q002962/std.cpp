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
vector<pair<int, int>> v[N];
ll f[N], s[N];
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
    {
        int a, b, w;
        scanf("%d%d%d", &a, &b, &w);
        ll x, d;
        if (solve(a, b, m, x, d))
            v[d].push_back({x, w});
    }
    for (int d = 1; d <= m; ++d)
        if (!v[d].empty())
        {
            fill(f, f + d, 0);
            for (auto [x, w] : v[d])
                f[x] += w;
            for (int i = 0; i < m; ++i)
                s[i] += f[i % d];
        }
    int pos = 0, cnt = 1;
    for (int i = 1; i < m; ++i)
    {
        if (s[i] > s[pos])
            pos = i, cnt = 1;
        else if (s[i] == s[pos])
            ++cnt;
    }
    printf("%lld %d %d\n", s[pos], cnt, pos);
}
