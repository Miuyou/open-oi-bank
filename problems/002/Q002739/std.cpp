#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int f[18][N], d[N], h[N], eq[N], low[N];
void dfs(int x, int p)
{
    d[x] = d[p] + 1;
    f[0][x] = p;
    for (int j = 1; j < 18; ++j)
        f[j][x] = f[j - 1][f[j - 1][x]];
    eq[x] = eq[p] + (h[x] == h[p]);
    low[x] = low[p];
    int g = f[0][p];
    if (g && h[g] > h[p] && h[x] > h[p])
        low[x] = d[p];
    for (auto y : v[x])
        dfs(y, x);
}
int lca(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (d[f[i][x]] >= d[y])
            x = f[i][x];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
    {
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    }
    return f[0][x];
}
int child(int x, int z)
{
    for (int i = 17; i >= 0; --i)
        if (d[f[i][x]] > d[z])
            x = f[i][x];
    return x;
}
bool check(int x, int y)
{
    int z = lca(x, y);
    if (eq[x] + eq[y] > 2 * eq[z])
        return 0;
    if (max(low[x], low[y]) > d[z])
        return 0;
    if (x == z || y == z)
        return 1;
    return h[child(x, z)] < h[z] || h[child(y, z)] < h[z];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &h[i]);
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d", &p);
        v[p].push_back(i);
    }
    dfs(1, 0);
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        puts(check(x, y) ? "YES" : "NO");
    }
}
