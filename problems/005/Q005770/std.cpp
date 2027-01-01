#include <bits/stdc++.h>
using namespace std;
const int N = 410;
int n, mat[N], fa[N], pre[N], que[N], l, r;
bool vis[N], mark[N], tag[N];
vector<int> v[N];
int lca(int x, int y)
{
    memset(mark, 0, sizeof mark);
    while (1)
    {
        x = fa[x];
        mark[x] = 1;
        if (!mat[x])
            break;
        x = pre[mat[x]];
    }
    while (!mark[fa[y]])
        y = pre[mat[fa[y]]];
    return fa[y];
}
void shrink(int x, int y, int z)
{
    while (fa[x] != z)
    {
        tag[fa[x]] = tag[fa[mat[x]]] = 1;
        pre[x] = y;
        y = mat[x];
        x = pre[y];
    }
}
bool bfs(int s)
{
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        pre[i] = 0;
        vis[i] = 0;
    }
    l = r = 0;
    que[++r] = s;
    vis[s] = 1;
    while (l < r)
    {
        int x = que[++l];
        for (int y : v[x])
        {
            if (fa[x] == fa[y] || mat[x] == y)
                continue;
            if (vis[y])
            {
                int z = lca(x, y);
                memset(tag, 0, sizeof tag);
                shrink(x, y, z);
                shrink(y, x, z);
                for (int i = 1; i <= n; ++i)
                    if (tag[fa[i]])
                    {
                        fa[i] = z;
                        if (!vis[i])
                        {
                            vis[i] = 1;
                            que[++r] = i;
                        }
                    }
            }
            else if (!pre[y])
            {
                pre[y] = x;
                if (!mat[y])
                {
                    while (y)
                    {
                        int u = pre[y], t = mat[u];
                        mat[u] = y;
                        mat[y] = u;
                        y = t;
                    }
                    return true;
                }
                vis[mat[y]] = 1;
                que[++r] = mat[y];
            }
        }
    }
    return false;
}

const int M = 20010;
struct edge
{
    int x, y, w;
} e[M];
bool cmp(edge a, edge b)
{
    return a.w < b.w;
}
int m, k;
bool check(int u)
{
    for (int i = 1; i <= n; ++i)
    {
        v[i].clear();
        mat[i] = 0;
    }
    for (int i = 1; i <= u; ++i)
    {
        auto [x, y, w] = e[i];
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        if (!mat[i] && bfs(i) && ++cnt == k)
            return true;
    return false;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> e[i].x >> e[i].y >> e[i].w;
    sort(e + 1, e + m + 1, cmp);
    int lo = 1, hi = m + 1;
    while (lo < hi)
    {
        int mid = (lo + hi) / 2;
        if (check(mid))
            hi = mid;
        else
            lo = mid + 1;
    }
    cout << (lo > m ? -1 : e[lo].w);
}
