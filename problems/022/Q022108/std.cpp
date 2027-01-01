#include <bits/stdc++.h>
using namespace std;
const int N = 310, mod = 998244353;
char a[N][N];
int f[N][N], g[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    f[0][1] = g[n + 1][m] = 1;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            f[i][j] = (f[i - 1][j] + f[i][j - 1]) % mod;
    for (int i = n; i; --i)
        for (int j = m; j; --j)
            g[i][j] = (g[i + 1][j] + g[i][j + 1]) % mod;
    f[0][1] = g[n + 1][m] = 0;
    long long ans = 0;
    for (int k = 1; k * 2 <= n + m - 1; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= m; ++j)
            {
                if (a[i][j] != a[i + 1][j])
                    ans = (ans + 1LL * f[i][j] * g[i + 1][j]) % mod;
                if (a[i][j] != a[i][j + 1])
                    ans = (ans + 1LL * f[i][j] * g[i][j + 1]) % mod;
            }
        }
        for (int i = n; i; --i)
        {
            for (int j = m; j; --j)
            {
                int t = 0;
                if (a[i][j] == a[i - 1][j])
                    t += f[i - 1][j];
                if (a[i][j] == a[i][j - 1])
                    t += f[i][j - 1];
                f[i][j] = t % mod;
            }
        }
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= m; ++j)
            {
                int t = 0;
                if (a[i][j] == a[i + 1][j])
                    t += g[i + 1][j];
                if (a[i][j] == a[i][j + 1])
                    t += g[i][j + 1];
                g[i][j] = t % mod;
            }
        }
    }
    cout << ans;
}
