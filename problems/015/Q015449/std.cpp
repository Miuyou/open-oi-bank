#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[18][N], dep[N];
void build(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        cin >> fa[0][i];
        dep[i] = dep[fa[0][i]] + 1;
    }
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n; ++i)
            fa[j][i] = fa[j - 1][fa[j - 1][i]];
    }
}
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    int d = dep[x] - dep[y];
    for (int j = 0; j < 18; ++j)
        if (d >> j & 1)
            x = fa[j][x];
    if (x == y)
        return x;
    for (int j = 17; j >= 0; --j)
    {
        if (fa[j][x] != fa[j][y])
        {
            x = fa[j][x];
            y = fa[j][y];
        }
    }
    return fa[0][x];
}
long long up[N], down[N];
int main()
{
    int n, q;
    cin >> n >> q;
    build(n);
    while (q--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        int a = lca(u, v);
        up[u] += w;
        up[a] -= w;
        down[v] += w;
        down[a] -= w;
    }
    for (int i = n; i >= 2; --i)
    {
        up[fa[0][i]] += up[i];
        down[fa[0][i]] += down[i];
    }
    for (int i = 2; i <= n; ++i)
    {
        cout << min(up[i], down[i]) << " " << abs(up[i] - down[i]) << "\n";
    }
}
