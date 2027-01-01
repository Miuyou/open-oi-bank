#include <bits/stdc++.h>
using namespace std;
const int N = 410;
int n, a[N], mat[N], fa[N], pre[N], que[N], l, r;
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
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        for (int j = 1; j < i; ++j)
            if (gcd(a[i], a[j]) == 1)
            {
                v[i].push_back(j);
                v[j].push_back(i);
            }
    }
    int ans = n;
    for (int i = 1; i <= n; ++i)
        if (!mat[i] && bfs(i))
            --ans;
    cout << ans;
}
