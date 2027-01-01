#include <bits/stdc++.h>
using namespace std;
const int N = 300010, M = 300010;
int n, m;

struct edge
{
    int y, id;
};
vector<edge> v[N];
int dfn[N], low[N], tot, c[N], cnt;
bool cut[M];
void dfs(int x, int from)
{
    dfn[x] = low[x] = ++tot;
    for (auto [y, id] : v[x])
        if (id != from)
        {
            if (!dfn[y])
            {
                dfs(y, id);
                low[x] = min(low[x], low[y]);
                if (low[y] > dfn[x])
                    cut[id] = 1;
            }
            else
                low[x] = min(low[x], dfn[y]);
        }
}
void paint(int x)
{
    c[x] = cnt;
    for (auto [y, id] : v[x])
        if (!cut[id] && !c[y])
            paint(y);
}
void build()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        if (!c[i])
        {
            ++cnt;
            paint(i);
        }
}

vector<int> g[N];
int a[N], sum[N], pw[N], id[N];

int d[N], f[19][N];
void init(int x, int p)
{
    sum[x] = sum[p] + (x > n);
    d[x] = d[p] + 1;
    f[0][x] = p;
    for (int i = 1; i < 19; ++i)
        f[i][x] = f[i - 1][f[i - 1][x]];
    for (int y : g[x])
        if (y != p)
            init(y, x);
}
int lca(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    for (int i = 18; i >= 0; --i)
        if (d[f[i][x]] >= d[y])
            x = f[i][x];
    if (x == y)
        return x;
    for (int i = 18; i >= 0; --i)
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    return f[0][x];
}

int main()
{
    build();
    pw[0] = 1;
    for (int x = 1; x <= n; ++x)
    {
        a[c[x]]++;
        pw[x] = pw[x - 1] * 2 % 998244353;
        for (auto [y, k] : v[x])
            if (cut[k])
                g[x].push_back(y);
    }
    int k = n;
    for (int x = 1; x <= n; ++x)
        if (a[c[x]] > 1)
        {
            if (!id[c[x]])
                id[c[x]] = ++k;
            int y = id[c[x]];
            g[x].push_back(y);
            g[y].push_back(x);
        }
    init(1, 0);
    int q;
    cin >> q;
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int z = lca(x, y);
        cout << pw[sum[x] + sum[y] - 2 * sum[z] + (z > n)] << "\n";
    }
}
