#include <bits/stdc++.h>
using namespace std;
const int N = 2010, inf = 1000000;
int a[2][N][2], sz[2][N], f[N][N], tot;
int read(int t)
{
    char c;
    cin >> c;
    if (c == '0')
        return 0;
    int x = ++tot;
    sz[t][x] = 1;
    for (int i = 0; i < 2; ++i)
    {
        int y = read(t);
        a[t][x][i] = y;
        sz[t][x] += sz[t][y];
    }
    return x;
}
int dfs(int x, int y)
{
    if (sz[0][x] != sz[1][y])
        return inf;
    if (!x)
        return 0;
    if (f[x][y] != -1)
        return f[x][y];
    int l = a[0][x][0], r = a[0][x][1], u = a[1][y][0], v = a[1][y][1];
    return f[x][y] = min({inf, dfs(l, u) + dfs(r, v), 1 + dfs(l, v) + dfs(r, u)});
}
int main()
{
    read(0);
    tot = 0;
    read(1);
    memset(f, -1, sizeof f);
    int z = dfs(1, 1);
    cout << (z == inf ? -1 : z);
}
