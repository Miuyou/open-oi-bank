#include <bits/stdc++.h>
using namespace std;
const int N = 210;
vector<int> v[N];
long long f[N][410], g[N][410];
int a[N], t;
void dfs(int x, int fa)
{
    for (int i = 0; i <= t; ++i)
        f[x][i] = g[x][i] = a[x];
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        for (int j = t; j >= 1; --j)
        {
            for (int b = 0; b < j; ++b)
            {
                g[x][j] = max(g[x][j], f[x][j - b - 1] + g[y][b]);
                if (b + 2 <= j)
                {
                    f[x][j] = max(f[x][j], f[x][j - b - 2] + f[y][b]);
                    g[x][j] = max(g[x][j], g[x][j - b - 2] + f[y][b]);
                }
            }
        }
    }
}
int main()
{
    int n;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    cout << g[1][t];
}
