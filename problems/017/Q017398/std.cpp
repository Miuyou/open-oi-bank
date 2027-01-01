#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;

long long inv(long long x)
{
    long long r = 1;
    for (int i = mod - 2; i; i >>= 1)
    {
        if (i & 1)
            r = r * x % mod;
        x = x * x % mod;
    }
    return r;
}

using ll = long long;
const int N = 100005;
struct Edge
{
    int v;
    ll h, w;
};
struct Pair
{
    ll a, b;
};
struct Sum
{
    ll d, a, b;
    void change(Edge e, Pair y, int sign)
    {
        ll x = (e.w % mod + mod) % mod;
        ll t = (x * x + 2 * x * y.a + y.b) % mod;
        d += sign * e.h;
        a = ((a + sign * e.h * (x + y.a)) % mod + mod) % mod;
        b = ((b + sign * e.h * t) % mod + mod) % mod;
    }
    Pair get()
    {
        ll t = inv(d);
        return {a * t % mod, b * t % mod};
    }
} f[N];
vector<Edge> g[N];
Pair down[N];
ll ans[N];
void dfs(int u, int fa)
{
    for (auto e : g[u])
        if (e.v != fa)
        {
            dfs(e.v, u);
            f[u].change(e, down[e.v], 1);
        }
    down[u] = f[u].get();
}
void reroot(int u, int fa)
{
    auto [a, b] = f[u].get();
    ans[u] = (b - a * a % mod + mod) % mod;
    for (auto e : g[u])
        if (e.v != fa)
        {
            Sum t = f[u];
            t.change(e, down[e.v], -1);
            f[e.v].change(e, t.get(), 1);
            reroot(e.v, u);
        }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> f[i].d;
    for (int i = 1, u, v, h, w; i < n; ++i)
    {
        cin >> u >> v >> h >> w;
        g[u].push_back({v, h, w});
        g[v].push_back({u, h, w});
    }
    dfs(1, 0);
    reroot(1, 0);
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
