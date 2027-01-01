#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 1000000007;
int a[N], g[1000010], f[N][4];
int main()
{
    int n, k;
    cin >> n >> k;
    int m = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int i = 1; i <= m; ++i)
    {
        while (g[i] == g[i - 1] || g[i] == g[i / 2])
            ++g[i];
    }
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = min(i, k); j >= 1; --j)
        {
            for (int r = 0; r < 4; ++r)
            {
                int t = r ^ g[a[i]];
                f[j][t] = (f[j][t] + f[j - 1][r]) % mod;
            }
        }
    }
    cout << f[k][0];
}
