#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[N][19], dep[N];
long long a[N];
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    for (int j = 18; j >= 0; --j)
        if (dep[x] - dep[y] >= (1 << j))
            x = f[x][j];
    if (x == y)
        return x;
    for (int j = 18; j >= 0; --j)
    {
        if (f[x][j] != f[y][j])
            x = f[x][j], y = f[y][j];
    }
    return f[x][0];
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i][0];
        dep[i] = dep[f[i][0]] + 1;
        for (int j = 1; j <= 18; ++j)
            f[i][j] = f[f[i][j - 1]][j - 1];
    }
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        a[u] += w;
        a[v] += w;
        a[lca(u, v)] -= w;
    }
    for (int x = n; x > 1; --x)
        a[f[x][0]] += a[x];
    for (int i = 1; i <= n; ++i)
        cout << a[i] << " ";
}
