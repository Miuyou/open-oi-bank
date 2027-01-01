#include <bits/stdc++.h>
using namespace std;
const int M = 100010, mod = 998244353;
int f[M], g[M];
int main()
{
    int n, m;
    cin >> n >> m;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w, t;
        cin >> w >> t;
        long long d = 1LL * w * t;
        if (d > m)
            continue;
        for (int j = 0; j <= m; ++j)
        {
            g[j] = j >= d ? f[j - d] : 0;
            if (j >= w)
                g[j] = (g[j] + g[j - w]) % mod;
        }
        for (int j = 0; j <= m; ++j)
            f[j] = (f[j] + g[j]) % mod;
    }
    cout << f[m];
}
