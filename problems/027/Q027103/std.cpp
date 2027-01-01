#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int n, q, d, tot, a[N], l[N], r[N], b[N * 2], f[N][17], dep[N], cnt[N];
bool vis[N];
long long sum, ans[N];
vector<int> v[N];
struct query
{
    int l, r, z, id, block;
    bool operator<(const query &y) const
    {
        if (block != y.block)
            return block < y.block;
        return r < y.r;
    }
} t[N];

void dfs(int x)
{
    l[x] = ++tot;
    b[tot] = x;
    for (int y : v[x])
    {
        dep[y] = dep[x] + 1;
        for (int i = 1; i <= 16; ++i)
            f[y][i] = f[f[y][i - 1]][i - 1];
        dfs(y);
    }
    r[x] = ++tot;
    b[tot] = x;
}

int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    for (int i = 16; i >= 0; --i)
        if ((dep[x] - dep[y]) >> i & 1)
            x = f[x][i];
    if (x == y)
        return x;
    for (int i = 16; i >= 0; --i)
    {
        if (f[x][i] != f[y][i])
        {
            x = f[x][i];
            y = f[y][i];
        }
    }
    return f[x][0];
}

void change(int x)
{
    int y = a[x];
    if (vis[x])
        cnt[y]--;
    int w = 0;
    if (y >= d)
        w += cnt[y - d];
    if (d && y + d <= n)
        w += cnt[y + d];
    if (vis[x])
        sum -= w;
    else
    {
        sum += w;
        cnt[y]++;
    }
    vis[x] = !vis[x];
}

int main()
{
    cin >> n >> q >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i][0];
        if (i > 1)
            v[f[i][0]].push_back(i);
    }
    dfs(1);
    int len = sqrt(2 * n);
    for (int i = 1, x, y; i <= q; ++i)
    {
        cin >> x >> y;
        if (l[x] > l[y])
            swap(x, y);
        int z = lca(x, y);
        int u = z == x ? l[x] : r[x];
        t[i] = {u, l[y], z == x ? 0 : z, i, u / len};
    }
    sort(t + 1, t + q + 1);
    int u = 1, w = 0;
    for (int i = 1; i <= q; ++i)
    {
        while (u > t[i].l)
            change(b[--u]);
        while (w < t[i].r)
            change(b[++w]);
        while (u < t[i].l)
            change(b[u++]);
        while (w > t[i].r)
            change(b[w--]);
        if (t[i].z)
            change(t[i].z);
        ans[t[i].id] = sum;
        if (t[i].z)
            change(t[i].z);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
