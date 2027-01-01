#include <bits/stdc++.h>
using namespace std;
const int N = 50010, mod = 998244353;
int f[2][N], g[2][N], s[2];
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    f[0][0] = f[1][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int d, a;
        cin >> d >> a;
        s[d] += a;
        for (int j = s[d]; j >= a; --j)
            f[d][j] = (f[d][j] + f[d][j - a]) % mod;
    }
    for (int d = 0; d < 2; ++d)
    {
        for (int j = 0; j <= s[d]; ++j)
        {
            int k = abs(2 * j - s[d]);
            g[d][k] = (g[d][k] + f[d][j]) % mod;
        }
    }
    for (int j = 1; j <= s[1]; ++j)
        g[1][j] = (g[1][j] + g[1][j - 1]) % mod;
    long long ans = 0;
    for (int x = 0; x <= s[0]; ++x)
    {
        int a = max(0, l - x), b = min(s[1], r - x);
        if (a > b)
            continue;
        int z = (g[1][b] - (a ? g[1][a - 1] : 0) + mod) % mod;
        ans = (ans + 1LL * z * g[0][x]) % mod;
    }
    cout << ans;
}
