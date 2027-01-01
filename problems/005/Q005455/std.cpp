#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int f[18][N], d[N];
void dfs(int x, int fa)
{
    d[x] = d[fa] + 1;
    f[0][x] = fa;
    for (int i = 1; i < 18; ++i)
        f[i][x] = f[i - 1][f[i - 1][x]];
    for (int y : v[x])
        if (y != fa)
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
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    return f[0][x];
}

int dist(int x, int y)
{
    return d[x] + d[y] - 2 * d[lca(x, y)];
}
int main()
{
    int q;
    cin >> n >> q;
    read();
    dfs(1, 0);
    while (q--)
    {
        int a, b, c, e;
        cin >> a >> b >> c >> e;
        int t = dist(a, b) + dist(c, e) - min(dist(a, c) + dist(b, e), dist(a, e) + dist(b, c));
        cout << max(0, t / 2 + 1) << "\n";
    }
}
