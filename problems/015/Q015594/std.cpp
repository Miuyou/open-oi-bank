#include <bits/stdc++.h>
using namespace std;
const int N = 510, mod = 1000000007;
int d[N][N], f[N][N];
vector<int> g[N][2];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v, c;
        cin >> u >> v >> c;
        g[u][c].push_back(v);
    }
    for (int i = 1; i <= n; ++i)
        fill(d[i] + 1, d[i] + n + 1, -1);
    d[1][n] = 0;
    f[1][n] = 1;
    queue<pair<int, int>> q;
    q.push({1, n});
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int c = 0; c < 2; ++c)
        {
            for (int u : g[x][c])
            {
                for (int v : g[y][1 - c])
                {
                    if (d[u][v] == -1)
                    {
                        d[u][v] = d[x][y] + 1;
                        q.push({u, v});
                    }
                    if (d[u][v] == d[x][y] + 1)
                        f[u][v] = (f[u][v] + f[x][y]) % mod;
                }
            }
        }
    }
    cout << d[n][1] << " " << f[n][1];
}
