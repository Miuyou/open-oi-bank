#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
const long long inf = 1LL << 60;
int p[N];
long long f[N][81][2], g[81][2];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int x = 1; x <= n; ++x)
    {
        for (int i = 0; i <= k; ++i)
            f[x][i][0] = f[x][i][1] = -inf;
        f[x][0][0] = 0;
        cin >> f[x][1][1];
    }
    for (int y = n; y > 1; --y)
    {
        int x = p[y];
        for (int i = 0; i <= k; ++i)
            g[i][0] = g[i][1] = -inf;
        for (int i = 0; i <= k; ++i)
        {
            for (int t = 0; t < 2; ++t)
                if (f[x][i][t] != -inf)
                {
                    for (int j = 0; j <= k && i + j <= k + 1; ++j)
                    {
                        for (int u = 0; u < 2; ++u)
                            if (f[y][j][u] != -inf)
                            {
                                int l = i + j - t * u;
                                if (l <= k)
                                    g[l][t] = max(g[l][t], f[x][i][t] + f[y][j][u]);
                            }
                    }
                }
        }
        for (int i = 0; i <= k; ++i)
        {
            f[x][i][0] = g[i][0];
            f[x][i][1] = g[i][1];
        }
    }
    long long ans = max(f[1][k][0], f[1][k][1]);
    if (ans == -inf)
        cout << "NONE";
    else
        cout << ans;
}
