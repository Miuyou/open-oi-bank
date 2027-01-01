#include <bits/stdc++.h>
using namespace std;
const int N = 2510, mod = 1000000007;
long long f[2][N], s[2][N];
int main()
{
    int n, m, d, l, r;
    cin >> n >> m >> d;
    cin >> l >> r;
    for (int x = l; x <= r; ++x)
        f[0][x] = 1;
    for (int i = 2; i <= n; ++i)
    {
        cin >> l >> r;
        for (int t = 0; t < 2; ++t)
            for (int x = 1; x <= m; ++x)
                s[t][x] = (s[t][x - 1] + f[t][x]) % mod;
        memset(f, 0, sizeof f);
        for (int x = l; x <= r; ++x)
        {
            int L = max(1, x - d), R = min(m, x + d);
            for (int t = 0; t < 2; ++t)
            {
                long long w = s[t][R] - s[t][L - 1] - s[t][x] + s[t][x - 1];
                if (t)
                    w += s[0][m] - s[0][R] + s[0][L - 1];
                f[t][x] = (w % mod + mod) % mod;
            }
        }
    }
    long long ans = 0;
    for (int x = 1; x <= m; ++x)
        ans = (ans + f[1][x]) % mod;
    cout << ans;
}
