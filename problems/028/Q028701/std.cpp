#include <bits/stdc++.h>
using namespace std;
const int N = 40005, K = 16;

int n, q, kind[N], up[N][K], tin[N], tout[N], seq[2 * N], timer;
vector<int> child[N];

void dfs(int v)
{
    seq[tin[v] = ++timer] = v;
    for (int w : child[v])
        dfs(w);
    seq[tout[v] = ++timer] = v;
}

bool above(int x, int y)
{
    return tin[x] <= tin[y] && tout[y] <= tout[x];
}

int lca(int u, int v)
{
    if (above(u, v))
        return u;
    for (int i = K - 1; i >= 0; --i)
    {
        int x = up[u][i];
        if (x && !above(x, v))
            u = x;
    }
    return up[u][0];
}

int freq[N], num[N], prv[N], nxt[N];
bool odd[N];

void shift(int c, int d)
{
    int x = freq[c], y = x + d;
    if (y && num[y]++ == 0)
    {
        int a = d == 1 ? x : prv[x], b = nxt[a];
        prv[y] = a;
        nxt[y] = b;
        nxt[a] = prv[b] = y;
    }
    if (x && --num[x] == 0)
    {
        nxt[prv[x]] = nxt[x];
        prv[nxt[x]] = prv[x];
    }
    freq[c] = y;
}

void flip(int v)
{
    shift(kind[v], odd[v] ? -1 : 1);
    odd[v] = !odd[v];
}

struct Edit
{
    int v, c;
} ed[N];

void applyEdit(int i)
{
    auto &[v, c] = ed[i];
    if (odd[v])
        shift(kind[v], -1);
    swap(kind[v], c);
    if (odd[v])
        shift(kind[v], 1);
}

pair<int, int> choose(int u, int v)
{
    int a = kind[u], b = kind[v];
    int low = (u != v && a == b) ? 2 : 1;
    int high = min(freq[a], freq[b]);
    int types = 0, best = 0, ways = 0;
    for (int h = prv[0]; h >= low; h = prv[h])
    {
        types += num[h];
        if (h > high)
            continue;
        int val = h * types;
        if (val > best)
            best = val, ways = 1;
        else if (val == best)
            ++ways;
    }
    return {best, ways};
}

int block;

struct Query
{
    int l, r, t, u, v, z, id;
    bool operator<(const Query &o) const
    {
        int a = (l - 1) / block, b = (o.l - 1) / block;
        if (a != b)
            return a < b;
        int x = (r - 1) / block, y = (o.r - 1) / block;
        if (x != y)
            return a % 2 ? x > y : x < y;
        if (t != o.t)
            return (a + x) % 2 ? t > o.t : t < o.t;
        return id < o.id;
    }
} ask[N];
pair<int, int> ans[N];

int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> kind[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> up[i][0];
        if (i > 1)
            child[up[i][0]].push_back(i);
        for (int j = 1; j < K; ++j)
            up[i][j] = up[up[i][j - 1]][j - 1];
    }
    dfs(1);
    int m = 0, k = 0;
    for (int i = 1; i <= q; ++i)
    {
        int op, u, v;
        cin >> op >> u >> v;
        if (op == 1)
        {
            ed[++k] = {u, v};
            continue;
        }
        if (tin[u] > tin[v])
            swap(u, v);
        int z = lca(u, v);
        ++m;
        if (z == u)
            ask[m] = {tin[u], tin[v], k, u, v, 0, m};
        else
            ask[m] = {tout[u], tin[v], k, u, v, z, m};
    }
    int w = max(n, q);
    block = 1;
    while (1LL * block * block * block < 1LL * w * w)
        ++block;
    sort(ask + 1, ask + m + 1);
    int l = 1, r = 0, t = 0;
    for (int i = 1; i <= m; ++i)
    {
        auto req = ask[i];
        while (t < req.t)
            applyEdit(++t);
        while (t > req.t)
            applyEdit(t--);
        while (l > req.l)
            flip(seq[--l]);
        while (r < req.r)
            flip(seq[++r]);
        while (l < req.l)
            flip(seq[l++]);
        while (r > req.r)
            flip(seq[r--]);
        if (req.z)
            flip(req.z);
        ans[req.id] = choose(req.u, req.v);
        if (req.z)
            flip(req.z);
    }
    for (int i = 1; i <= m; ++i)
        cout << ans[i].first << " " << ans[i].second << "\n";
    return 0;
}
