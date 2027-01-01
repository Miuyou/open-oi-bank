#include <bits/stdc++.h>
using namespace std;
const int N = 110, M = 4010, mod = 998244353;
int f[N][M], g[M];
int main()
{
    int n, m;
    cin >> n >> m;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w, t;
        cin >> w >> t;
        long long d = 1LL * w * t;
        if (d > m)
            continue;
        for (int k = i; k; --k)
        {
            for (int j = 0; j <= m; ++j)
            {
                g[j] = j >= d ? 1LL * k * f[k - 1][j - d] % mod : 0;
                if (j >= w)
                    g[j] = (g[j] + g[j - w]) % mod;
                f[k][j] = (f[k][j] + g[j]) % mod;
            }
        }
    }
    int ans = 0;
    for (int k = 1; k <= n; ++k)
        ans = (ans + f[k][m]) % mod;
    cout << ans;
}
