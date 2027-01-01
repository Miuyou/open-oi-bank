#include <bits/stdc++.h>
using namespace std;
const int N = 190, mod = 998244353;
long long f[N][N], g[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    int r = 3 * m;
    f[m][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        for (int x = 0; x <= m; ++x)
        {
            for (int y = 0; x + y <= m; ++y)
            {
                if (!f[x][y])
                    continue;
                int z = r - 3 * x - 2 * y;
                if (x)
                    g[x - 1][y + (a == 1)] += f[x][y] * x;
                if (y && a <= 2)
                    g[x][y - 1] += f[x][y] * y;
                if (z && a == 1)
                    g[x][y] += f[x][y] * z;
            }
        }
        for (int x = 0; x <= m; ++x)
        {
            for (int y = 0; x + y <= m; ++y)
            {
                f[x][y] = g[x][y] % mod;
                g[x][y] = 0;
            }
        }
        r -= a;
    }
    long long ans = 0;
    for (int x = 0; x <= m; ++x)
        for (int y = 0; x + y <= m; ++y)
            ans += f[x][y];
    cout << ans % mod;
}
