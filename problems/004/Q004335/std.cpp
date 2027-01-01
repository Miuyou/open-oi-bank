#include <bits/stdc++.h>
using namespace std;
int g[205][205], vis[410], id;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 2; i <= n; ++i)
        for (int j = 2; j <= m; ++j)
        {
            ++id;
            for (int t = 2; t <= i - 2; ++t)
            {
                int z = g[t][j] ^ g[i - t][j];
                if (z <= i + j)
                    vis[z] = id;
            }
            for (int t = 2; t <= j - 2; ++t)
            {
                int z = g[i][t] ^ g[i][j - t];
                if (z <= i + j)
                    vis[z] = id;
            }
            while (vis[g[i][j]] == id)
                ++g[i][j];
        }
    int ans = 0;
    for (int i = 2; i <= n - 2; ++i)
        ans += g[i][m] == g[n - i][m];
    for (int j = 2; j <= m - 2; ++j)
        ans += g[n][j] == g[n][m - j];
    cout << ans;
}
