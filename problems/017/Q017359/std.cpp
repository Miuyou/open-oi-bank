#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 1000000007;
int a[N], p[N][N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int last = 0;
    p[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1 && a[i - 1] > a[i])
            last = i - 1;
        for (int t = 0; t <= k; ++t)
        {
            int v = 0;
            for (int d = 1, w = 1; d <= t && w <= i; ++d, w *= 10)
            {
                int l = max(last, i - 10 * w + 1), r = i - w;
                if (l > r)
                    continue;
                int z = p[r][t - d];
                if (l)
                    z = (z - p[l - 1][t - d] + mod) % mod;
                v = (v + z) % mod;
            }
            p[i][t] = (p[i - 1][t] + v) % mod;
        }
    }
    cout << (p[n][k] - p[n - 1][k] + mod) % mod;
}
