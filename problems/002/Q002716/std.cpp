#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct node
{
    int a, b;
} g[18][N];
vector<int> v[N];
int f[18][N], d[N];
node merge(node x, node y)
{
    if (x.a < y.a)
        swap(x, y);
    return {x.a, max(x.b, y.a)};
}
void dfs(int x)
{
    d[x] = d[f[0][x]] + 1;
    for (int i = 1; i < 18; ++i)
    {
        int y = f[i - 1][x];
        f[i][x] = f[i - 1][y];
        g[i][x] = merge(g[i - 1][x], g[i - 1][y]);
    }
    for (auto y : v[x])
        dfs(y);
}
int get(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    node t = {0, 0};
    for (int i = 17; i >= 0; --i)
    {
        if (d[f[i][x]] >= d[y])
        {
            t = merge(t, g[i][x]);
            x = f[i][x];
        }
    }
    if (x == y)
        return t.b;
    for (int i = 17; i >= 0; --i)
    {
        if (f[i][x] != f[i][y])
        {
            t = merge(t, g[i][x]);
            t = merge(t, g[i][y]);
            x = f[i][x];
            y = f[i][y];
        }
    }
    return merge(t, merge(g[0][x], g[0][y])).b;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d%d", &f[0][i], &g[0][i].a);
        v[f[0][i]].push_back(i);
    }
    dfs(1);
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        printf("%d\n", get(x, y));
    }
}
