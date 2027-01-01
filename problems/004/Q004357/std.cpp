#include <bits/stdc++.h>
using namespace std;
int g[22][22][22][22], vis[410], id;
string a[22];
int next_value(int x, int y, int u, int v, int i, int j)
{
    return g[x][y][i - 1][j - 1] ^ g[x][j + 1][i - 1][v] ^ g[i + 1][y][u][j - 1] ^ g[i + 1][j + 1][u][v];
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] = " " + a[i];
    }
    for (int h = 1; h <= n; ++h)
        for (int w = 1; w <= m; ++w)
            for (int x = 1; x + h - 1 <= n; ++x)
                for (int y = 1; y + w - 1 <= m; ++y)
                {
                    int u = x + h - 1, v = y + w - 1;
                    ++id;
                    for (int i = x; i <= u; ++i)
                        for (int j = y; j <= v; ++j)
                            if (a[i][j] == '*')
                            {
                                int t = next_value(x, y, u, v, i, j);
                                if (t <= n * m)
                                    vis[t] = id;
                            }
                    int &z = g[x][y][u][v];
                    while (vis[z] == id)
                        ++z;
                }
    int ans = 0, r = 0, c = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '*' && !next_value(1, 1, n, m, i, j))
            {
                ++ans;
                if (!r)
                    r = i, c = j;
            }
    cout << ans << " " << r << " " << c;
}
