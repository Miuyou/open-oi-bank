#include <bits/stdc++.h>
using namespace std;
const int N = 200010, H = 19;
struct edge
{
    int u, v, d;
    bool operator<(const edge &e) const
    {
        return d < e.d;
    }
} e[N];
int n, f[N], sz[N], root[N], day[N], dep[N], up[H][N];
int ord[N], seq[N], cnt[N], tim;
vector<int> ch[N];
pair<int, int> t[4 * N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
void dfs(int u, int p)
{
    dep[u] = dep[p] + 1;
    up[0][u] = p;
    for (int j = 1; j < H; ++j)
        up[j][u] = up[j - 1][up[j - 1][u]];
    if (u <= n)
    {
        ord[u] = ++tim;
        seq[tim] = u;
        cnt[u] = 1;
    }
    for (int v : ch[u])
    {
        dfs(v, u);
        cnt[u] += cnt[v];
    }
}
int lca(int u, int v)
{
    if (dep[u] < dep[v])
        swap(u, v);
    int d = dep[u] - dep[v];
    for (int j = 0; j < H; ++j)
        if (d >> j & 1)
            u = up[j][u];
    if (u == v)
        return u;
    for (int j = H - 1; j >= 0; --j)
    {
        if (up[j][u] != up[j][v])
        {
            u = up[j][u];
            v = up[j][v];
        }
    }
    return up[0][u];
}
pair<int, int> join(pair<int, int> a, pair<int, int> b)
{
    return {min(a.first, b.first), max(a.second, b.second)};
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p] = {ord[l], ord[l]};
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
pair<int, int> query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return t[p];
    int mid = (l + r) / 2;
    if (y <= mid)
        return query(p * 2, l, mid, x, y);
    if (x > mid)
        return query(p * 2 + 1, mid + 1, r, x, y);
    return join(query(p * 2, l, mid, x, y), query(p * 2 + 1, mid + 1, r, x, y));
}
int main()
{
    int m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = root[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= m; ++i)
        cin >> e[i].u >> e[i].v >> e[i].d;
    sort(e + 1, e + m + 1);
    int tot = n;
    for (int i = 1; i <= m; ++i)
    {
        int x = find(e[i].u), y = find(e[i].v);
        if (x == y)
            continue;
        if (sz[x] < sz[y])
            swap(x, y);
        day[++tot] = e[i].d;
        ch[tot] = {root[x], root[y]};
        f[y] = x;
        sz[x] += sz[y];
        root[x] = tot;
    }
    ++tot;
    day[tot] = INT_MAX;
    for (int i = 1; i <= n; ++i)
        if (f[i] == i)
            ch[tot].push_back(root[i]);
    dfs(tot, 0);
    build(1, 1, n);
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        auto [x, y] = query(1, 1, n, l, r);
        int u = lca(seq[x], seq[y]);
        if (u == tot)
        {
            cout << "-1 0\n";
            continue;
        }
        for (int j = H - 1; j >= 0; --j)
        {
            int v = up[j][u];
            if (v && day[v] == day[u])
                u = v;
        }
        cout << day[u] << " " << cnt[u] << "\n";
    }
}
