#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, mod = 1000000007;
struct Expr
{
    ll a, b, c;
    ll get(ll x, ll y) const
    {
        return (a * x + b * y + c) % mod;
    }
};
Expr f[N], g[N];
pair<ll, ll> run(ll x, ll y, ll a, ll b, const vector<int> &call)
{
    ll s = (x + a) % mod, t = (y + b) % mod;
    for (int j : call)
    {
        ll u = f[j].get(s, t), v = g[j].get(s, t);
        ll ns = (t + u) % mod, nt = (x + v - s + mod) % mod;
        s = ns;
        t = nt;
    }
    return {(s + y) % mod, (t + x) % mod};
}
Expr build(ll c, ll x, ll y)
{
    return {(x - c + mod) % mod, (y - c + mod) % mod, c};
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        ll a, b;
        int m;
        cin >> a >> b >> m;
        vector<int> call(m);
        for (int &j : call)
            cin >> j;
        auto u = run(0, 0, a, b, call);
        auto v = run(1, 0, a, b, call);
        auto w = run(0, 1, a, b, call);
        f[i] = build(u.first, v.first, w.first);
        g[i] = build(u.second, v.second, w.second);
    }
    while (q--)
    {
        int i;
        ll x, y;
        cin >> i >> x >> y;
        cout << f[i].get(x, y) << " " << g[i].get(x, y) << "\n";
    }
}
