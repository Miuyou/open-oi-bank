#include <bits/stdc++.h>
using namespace std;
const int N = 190, M = 1510, mod = 1000000007;
int h[N], f[2][N][M];
int main()
{
    int n, m, ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    sort(h + 1, h + n + 1);
    f[0][0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int t = i % 2;
        memset(f[t], 0, sizeof f[t]);
        for (int j = 0; j < i; ++j)
        {
            long long d = 1LL * j * (h[i] - h[i - 1]);
            if (d > m)
                break;
            for (int x = 0; x + d <= m; ++x)
            {
                int y = x + d, w = f[1 - t][j][x];
                f[t][j][y] = (f[t][j][y] + w) % mod;
                f[t][j + 1][y] = (f[t][j + 1][y] + w) % mod;
                ans = (ans + w) % mod;
            }
        }
    }
    cout << ans;
}
