#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const int mod = 1000000007;
long long f[N][N];
int g[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int j = 1; j <= m; ++j)
    {
        cin >> f[1][j];
        g[1][j] = 1;
    }
    for (int i = 2; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int x;
            cin >> x;
            f[i][j] = -1e18;
            for (int k = max(1, j - 1); k <= min(m, j + 1); ++k)
            {
                long long t = f[i - 1][k] + x;
                if (t > f[i][j])
                {
                    f[i][j] = t;
                    g[i][j] = g[i - 1][k];
                }
                else if (t == f[i][j])
                    g[i][j] = (g[i][j] + g[i - 1][k]) % mod;
            }
        }
    }
    long long ans = *max_element(f[n] + 1, f[n] + m + 1);
    int cnt = 0;
    for (int j = 1; j <= m; ++j)
        if (f[n][j] == ans)
            cnt = (cnt + g[n][j]) % mod;
    cout << ans << " " << cnt;
}
