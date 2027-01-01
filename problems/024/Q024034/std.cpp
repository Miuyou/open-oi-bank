#include <bits/stdc++.h>
using namespace std;
const int inf = 1000000000;
int f[3][2][510], g[3][2][510];
int main()
{
    int n, m, b;
    cin >> n >> m >> b;
    memset(f, 63, sizeof f);
    f[0][0][0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        x = (x % m + m) % m;
        memset(g, 63, sizeof g);
        for (int j = 0; j <= 2; ++j)
        {
            for (int c = 0; c <= 1; ++c)
            {
                for (int r = 0; r < m; ++r)
                {
                    int v = f[j][c][r];
                    if (v >= inf)
                        continue;
                    int t = (r + x) % m, k = j + 1 - c;
                    g[j][0][t] = min(g[j][0][t], v);
                    if (k <= 2)
                        g[k][1][r] = min(g[k][1][r], v + 1);
                }
            }
        }
        memcpy(f, g, sizeof f);
    }
    int ans = min(f[2][0][b], f[2][1][b]);
    cout << (ans >= inf ? -1 : ans);
}
