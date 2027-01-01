#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[2010], g[2010][1010];
int main()
{
    int n;
    cin >> n;
    g[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a, p = max(0, i - 2);
        cin >> a;
        f[i] = max(f[i - 1], f[p] + a);
        for (int j = 0; j <= (i + 1) / 2; ++j)
        {
            if (f[i] == f[i - 1])
                g[i][j] = g[i - 1][j];
            if (j && f[i] == f[p] + a)
                g[i][j] = (g[i][j] + g[p][j - 1]) % mod;
        }
    }
    long long ans = g[n][0], h = 1;
    for (int j = 1; j <= (n + 1) / 2; ++j)
    {
        h = h * j * (2 * j - 1) % mod;
        ans = (ans + h * g[n][j]) % mod;
    }
    cout << ans;
}
