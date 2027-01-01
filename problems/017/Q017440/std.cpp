#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 998244353;
int a[210];
long long f[N], g[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int d = a[j];
            if (d > i)
                continue;
            f[i] = (f[i] + f[i - d]) % mod;
            g[i] = (g[i] + g[i - d] + f[i - d] * max(0, d - k + 1)) % mod;
        }
    }
    cout << ((n - k + 1) * f[n] - g[n] + mod) % mod;
}
