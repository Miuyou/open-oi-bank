#include <bits/stdc++.h>
using namespace std;
const int N = 80005;
const long long inf = 1LL << 60;
struct Edge
{
    int to, id, w;
};
struct Mat
{
    long long a[2][2];
} tr[4 * N];
vector<Edge> e[N];
multiset<long long> h[N];
int n, fa[N], sz[N], son[N], id[N], top[N], dfn[N], ed[N], rev[N], tot;
long long w[N], f[N], g[N], s[N];
Mat mul(Mat x, Mat y)
{
    Mat z;
    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < 2; ++j)
        {
            z.a[i][j] = -inf;
            for (int k = 0; k < 2; ++k)
            {
                if (x.a[i][k] == -inf || y.a[k][j] == -inf)
                    continue;
                z.a[i][j] = max(z.a[i][j], x.a[i][k] + y.a[k][j]);
            }
        }
    }
    return z;
}
void dfs(int x, int p)
{
    fa[x] = p;
    sz[x] = 1;
    for (auto t : e[x])
    {
        int y = t.to;
        if (y == p)
            continue;
        id[t.id] = y;
        w[y] = t.w;
        dfs(y, x);
        sz[x] += sz[y];
        if (sz[y] > sz[son[x]])
            son[x] = y;
        g[x] += f[y];
        f[x] = max(f[x], w[y] + g[y] - f[y]);
    }
    f[x] += g[x];
    s[x] = g[x] - f[son[x]];
    for (auto t : e[x])
    {
        int y = t.to;
        if (y != p && y != son[x])
            h[x].insert(w[y] + g[y] - f[y]);
    }
}
void dfs2(int x, int t)
{
    top[x] = t;
    dfn[x] = ed[t] = ++tot;
    rev[tot] = x;
    if (son[x])
        dfs2(son[x], t);
    for (auto v : e[x])
    {
        int y = v.to;
        if (y != fa[x] && y != son[x])
            dfs2(y, y);
    }
}
Mat get(int x)
{
    long long d = h[x].empty() ? 0 : max(0LL, *h[x].rbegin());
    return {{{s[x] + d, s[x] + w[son[x]]}, {s[x], -inf}}};
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        tr[p] = get(rev[l]);
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    tr[p] = mul(tr[p * 2], tr[p * 2 + 1]);
}
void change(int p, int l, int r, int x)
{
    if (l == r)
    {
        tr[p] = get(rev[l]);
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        change(p * 2, l, m, x);
    else
        change(p * 2 + 1, m + 1, r, x);
    tr[p] = mul(tr[p * 2], tr[p * 2 + 1]);
}
Mat ask(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return tr[p];
    int m = (l + r) / 2;
    if (y <= m)
        return ask(p * 2, l, m, x, y);
    if (x > m)
        return ask(p * 2 + 1, m + 1, r, x, y);
    return mul(ask(p * 2, l, m, x, y), ask(p * 2 + 1, m + 1, r, x, y));
}
void update(int x, int v)
{
    int u = fa[x];
    if (x != son[u])
    {
        h[u].erase(h[u].find(w[x] + g[x] - f[x]));
        h[u].insert(v + g[x] - f[x]);
    }
    w[x] = v;
    while (u)
    {
        change(1, 1, n, dfn[u]);
        int t = top[u], p = fa[t];
        Mat a = ask(1, 1, n, dfn[t], ed[t]);
        if (p)
        {
            s[p] -= f[t];
            h[p].erase(h[p].find(w[t] + g[t] - f[t]));
        }
        f[t] = max(a.a[0][0], a.a[0][1]);
        g[t] = max(a.a[1][0], a.a[1][1]);
        if (p)
        {
            s[p] += f[t];
            h[p].insert(w[t] + g[t] - f[t]);
        }
        u = p;
    }
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i < n; ++i)
    {
        int x, y, z;
        cin >> x >> y >> z;
        e[x].push_back({y, i, z});
        e[y].push_back({x, i, z});
    }
    dfs(1, 0);
    dfs2(1, 1);
    build(1, 1, n);
    while (q--)
    {
        int x, v;
        cin >> x >> v;
        update(id[x], v);
        cout << f[1] << '\n';
    }
}
