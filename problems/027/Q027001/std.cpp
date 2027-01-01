#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
vector<int> g[N], in[N];
int dfn[N], last[N], pos[N], pa[N], tot, s[N], a[N], mn[4 * N];
int f[17][N], dep[N];
long long b[N];

void dfs(int x)
{
    dfn[x] = ++tot;
    pos[tot] = x;
    for (int y : g[x])
    {
        if (!dfn[y])
        {
            pa[tot + 1] = dfn[x];
            dfs(y);
        }
        in[dfn[y]].push_back(dfn[x]);
    }
    last[dfn[x]] = tot;
}

void add(int k, int l, int r, int x, int y, int w)
{
    if (x <= l && r <= y)
    {
        mn[k] = min(mn[k], w);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        add(k * 2, l, mid, x, y, w);
    if (y > mid)
        add(k * 2 + 1, mid + 1, r, x, y, w);
}

int get(int k, int l, int r, int x)
{
    if (l == r)
        return mn[k];
    int mid = (l + r) / 2;
    if (x <= mid)
        return min(mn[k], get(k * 2, l, mid, x));
    return min(mn[k], get(k * 2 + 1, mid + 1, r, x));
}

int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    for (int i = 16; i >= 0; --i)
        if (dep[x] - (1 << i) >= dep[y])
            x = f[i][x];
    if (x == y)
        return x;
    for (int i = 16; i >= 0; --i)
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
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
    }
    dfs(1);
    memset(mn, 63, sizeof mn);
    for (int x = n; x >= 2; --x)
    {
        s[x] = pa[x];
        for (int u : in[x])
        {
            if (u < x)
                s[x] = min(s[x], u);
            if (u > x)
                s[x] = min(s[x], get(1, 1, n, u));
        }
        add(1, 1, n, x, last[x], s[x]);
    }
    b[1] = a[1];
    for (int x = 2; x <= n; ++x)
    {
        int y = pa[x];
        if (y > s[x])
        {
            for (int i = 16; i >= 0; --i)
                if (f[i][y] > s[x])
                    y = f[i][y];
            y = f[0][y];
        }
        f[0][x] = y;
        for (int i = 1; i <= 16; ++i)
            f[i][x] = f[i - 1][f[i - 1][x]];
        dep[x] = dep[y] + 1;
        b[x] = b[y] + a[pos[x]];
    }
    while (q--)
    {
        int u, v;
        cin >> u >> v;
        int x = dfn[u], y = dfn[v];
        cout << b[x] + b[y] - 2 * b[lca(x, y)] << '\n';
    }
}
