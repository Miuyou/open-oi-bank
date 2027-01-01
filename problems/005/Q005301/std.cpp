#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = N * 31;
int rt[N], tr[M][2], cnt[M], tot;
int add(int x, int k, int v)
{
    int p = ++tot;
    cnt[p] = cnt[x] + 1;
    if (k >= 0)
    {
        int b = v >> k & 1;
        tr[p][b] = add(tr[x][b], k - 1, v);
        tr[p][b ^ 1] = tr[x][b ^ 1];
    }
    return p;
}
int a[N];
int fa[N][18], dep[N];
vector<int> v[N];
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (dep[fa[x][i]] >= dep[y])
            x = fa[x][i];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
        if (fa[x][i] != fa[y][i])
        {
            x = fa[x][i];
            y = fa[y][i];
        }
    return fa[x][0];
}
void dfs(int x, int f)
{
    fa[x][0] = f;
    dep[x] = dep[f] + 1;
    for (int i = 1; i < 18; ++i)
        fa[x][i] = fa[fa[x][i - 1]][i - 1];
    rt[x] = add(rt[f], 29, a[x]);
    for (int y : v[x])
        if (y != f)
            dfs(y, x);
}

int get(int p, int k, int t)
{
    int z = 0;
    for (int i = 29; i >= 0; --i)
    {
        int b = k >> i & 1;
        if (t >> i & 1)
        {
            z += cnt[tr[p][b]];
            b ^= 1;
        }
        p = tr[p][b];
    }
    return z + cnt[p];
}

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    while (q--)
    {
        int x, y, k, t;
        cin >> x >> y >> k >> t;
        int z = lca(x, y);
        int ans = get(rt[x], k, t) + get(rt[y], k, t) - get(rt[z], k, t) - get(rt[fa[z][0]], k, t);
        cout << ans << '\n';
    }
}
