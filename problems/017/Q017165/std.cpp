#include <bits/stdc++.h>
using namespace std;
const int N = 310, mod = 1000000007;
int a[N], f[2][N][N];
int main()
{
    int n, d, s = 0;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s += a[i];
    }
    if (s % 3)
    {
        cout << 0;
        return 0;
    }
    int m = s / 3;
    s = 0;
    f[0][0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int t = i % 2;
        memset(f[t], 0, sizeof f[t]);
        for (int x = 0; x <= m; ++x)
            for (int y = 0; y <= m; ++y)
            {
                int w = f[1 - t][x][y];
                if (!w)
                    continue;
                int z = s - x - y;
                for (int j = 0; j < 3; ++j)
                {
                    int u = x + (j == 0) * a[i], v = y + (j == 1) * a[i], h = z + (j == 2) * a[i];
                    if (max({u, v, h}) > m || max({u, v, h}) - min({u, v, h}) > d)
                        continue;
                    f[t][u][v] = (f[t][u][v] + w) % mod;
                }
            }
        s += a[i];
    }
    cout << f[n % 2][m][m];
}
