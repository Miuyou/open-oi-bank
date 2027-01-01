#include <bits/stdc++.h>
using namespace std;
const int N = 510;
vector<int> v[N];
int mat[N], vis[N], tim;
bool dfs(int x)
{
    for (int y : v[x])
    {
        if (vis[y] == tim)
            continue;
        vis[y] = tim;
        if (!mat[y] || dfs(mat[y]))
        {
            mat[y] = x;
            return true;
        }
    }
    return false;
}
int match(int n)
{
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++tim;
        if (dfs(i))
            ++ans;
    }
    return ans;
}
const int K = 100000 + 10;
int x[K], y[K], to[N], id[N * 2], cnt;
vector<int> g[N * 2], rev[N * 2], order;
bool seen[N * 2], f[N * 2], b[N * 2];
void dfs1(int u)
{
    seen[u] = true;
    for (int z : g[u])
    {
        if (!seen[z])
            dfs1(z);
    }
    order.push_back(u);
}
void dfs2(int u)
{
    id[u] = cnt;
    for (int z : rev[u])
    {
        if (!id[z])
            dfs2(z);
    }
}
void mark(int u, vector<int> a[], bool vis_node[])
{
    vis_node[u] = true;
    for (int z : a[u])
    {
        if (!vis_node[z])
            mark(z, a, vis_node);
    }
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= k; ++i)
    {
        scanf("%d%d", &x[i], &y[i]);
        v[x[i]].push_back(y[i]);
    }
    match(n);
    for (int i = 1; i <= m; ++i)
        to[mat[i]] = i;
    for (int i = 1; i <= k; ++i)
    {
        int u = x[i], z = n + y[i];
        if (mat[y[i]] == x[i])
            swap(u, z);
        g[u].push_back(z);
        rev[z].push_back(u);
    }
    for (int i = 1; i <= n + m; ++i)
    {
        if (!seen[i])
            dfs1(i);
    }
    reverse(order.begin(), order.end());
    for (int i : order)
    {
        if (!id[i])
        {
            cnt++;
            dfs2(i);
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!to[i])
            mark(i, g, f);
    }
    for (int i = 1; i <= m; ++i)
    {
        if (!mat[i])
            mark(n + i, rev, b);
    }
    for (int i = 1; i <= k; ++i)
    {
        int u = x[i], z = n + y[i];
        bool used = mat[y[i]] == x[i];
        if (used)
            swap(u, z);
        if (id[u] == id[z] || f[u] || b[z])
            putchar('B');
        else
            putchar(used ? 'A' : 'C');
    }
}
