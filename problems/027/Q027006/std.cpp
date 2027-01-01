#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
const int M = 2 * N;
const int mod = 998244353;
struct edge
{
    int y, w;
};
vector<edge> g[N];
vector<int> ch[M];
int n, tot, dfn[N], pa[N], w[N], num;
int f[18][M], dep[M], cnt[M], pw[N];
long long s[N], len[M], d[M];
bool on[N];

void dfs(int x, int p)
{
    dfn[x] = ++num;
    pa[x] = p;
    for (auto [y, v] : g[x])
    {
        if (y == p)
            continue;
        if (!dfn[y])
        {
            w[y] = v;
            dfs(y, x);
            if (!on[y])
                ch[x].push_back(y);
        }
        else if (dfn[y] < dfn[x])
        {
            int b = ++tot;
            ch[y].push_back(b);
            len[b] = v;
            for (int z = x; z != y; z = pa[z])
            {
                ch[b].push_back(z);
                on[z] = 1;
                s[z] = len[b];
                len[b] += w[z];
            }
        }
    }
}

void build(int x)
{
    for (int y : ch[x])
    {
        dep[y] = dep[x] + 1;
        f[0][y] = x;
        for (int i = 1; i < 18; ++i)
            f[i][y] = f[i - 1][f[i - 1][y]];
        d[y] = d[x];
        cnt[y] = cnt[x];
        if (x > n)
        {
            d[y] += min(s[y], len[x] - s[y]);
            cnt[y] += s[y] * 2 == len[x];
        }
        else if (y <= n)
            d[y] += w[y];
        build(y);
    }
}

int jump(int x, int k)
{
    for (int i = 17; i >= 0; --i)
        if (dep[x] - (1 << i) >= k)
            x = f[i][x];
    return x;
}

int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    x = jump(x, dep[y]);
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
    {
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    }
    return f[0][x];
}

int main()
{
    int m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, v;
        cin >> x >> y >> v;
        g[x].push_back({y, v});
        g[y].push_back({x, v});
    }
    tot = n;
    dfs(1, 0);
    build(1);
    pw[0] = 1;
    for (int i = 1; i <= n; ++i)
        pw[i] = pw[i - 1] * 2 % mod;
    while (q--)
    {
        int u, v;
        cin >> u >> v;
        int t = lca(u, v), k = cnt[u] + cnt[v];
        long long ans = d[u] + d[v];
        if (t <= n)
        {
            ans -= 2 * d[t];
            k -= 2 * cnt[t];
        }
        else
        {
            int x = jump(u, dep[t] + 1), y = jump(v, dep[t] + 1);
            long long a = abs(s[x] - s[y]);
            ans += min(a, len[t] - a) - d[x] - d[y];
            k += (2 * a == len[t]) - cnt[x] - cnt[y];
        }
        cout << ans << ' ' << pw[k] << '\n';
    }
}
