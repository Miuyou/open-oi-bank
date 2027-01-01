#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 1000000007;
int t[N], w[N];
long long f[2][N][2];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> t[i] >> w[i];
        if (t[i])
            s += w[i];
    }
    if (m == 1)
    {
        cout << (s == k);
        return 0;
    }
    f[1][0][0] = m;
    for (int i = 1; i < n; ++i)
    {
        int u = i % 2;
        memset(f[1 - u], 0, sizeof f[1 - u]);
        for (int j = 0; j <= k; ++j)
        {
            long long a = f[u][j][0], b = f[u][j][1];
            int x = j + (t[i] ? w[i] : 0), y = j + (t[i] ? 0 : w[i]);
            if (x <= k)
            {
                f[1 - u][x][0] = (f[1 - u][x][0] + a) % mod;
                f[1 - u][x][1] = (f[1 - u][x][1] + b) % mod;
            }
            if (y <= k)
            {
                f[1 - u][y][0] = (f[1 - u][y][0] + b) % mod;
                f[1 - u][y][1] = (f[1 - u][y][1] + a * (m - 1) + b * (m - 2)) % mod;
            }
        }
    }
    long long ans = 0;
    for (int d = 0; d <= 1; ++d)
    {
        int x = k - (t[n] == d ? 0 : w[n]);
        if (x >= 0)
            ans += f[n % 2][x][d];
    }
    cout << ans % mod;
}
