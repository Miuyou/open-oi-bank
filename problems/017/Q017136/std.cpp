#include <bits/stdc++.h>
using namespace std;
const int M = 310, K = 410, mod = 1000000007;
int f[K][M], l[K][M], r[K][M];
int main()
{
    int n, m, k, a, b;
    cin >> n >> m >> k >> a >> b;
    for (int x = a; x <= b; ++x)
        f[0][x] = 1;
    for (int i = 2; i <= n; ++i)
    {
        cin >> a >> b;
        for (int s = 0; s <= k; ++s)
            for (int y = 1; y <= m; ++y)
            {
                l[s][y] = (f[s][y] + (s ? l[s - 1][y - 1] : 0)) % mod;
                r[s][y] = (f[s][y] + (s ? r[s - 1][y + 1] : 0)) % mod;
            }
        for (int s = 0; s <= k; ++s)
            for (int y = 1; y <= m; ++y)
            {
                if (y < a || y > b)
                    f[s][y] = 0;
                else
                    f[s][y] = ((l[s][y] + r[s][y]) % mod - f[s][y] + mod) % mod;
            }
    }
    int ans = 0;
    for (int y = 1; y <= m; ++y)
        ans = (ans + f[k][y]) % mod;
    cout << ans;
}
