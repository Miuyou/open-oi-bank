#include <bits/stdc++.h>
using namespace std;
const int N = 3010, M = 2010, mod = 1000000007;
int p[N], l[N], r[N], g[N][M], sum[M];
int main()
{
    int n, k, ans = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> l[i];
    for (int i = 1; i <= n; ++i)
        cin >> r[i];
    for (int x = n; x >= 1; --x)
    {
        g[x][0] = (g[x][0] + 1) % mod;
        for (int i = 0; i <= k; ++i)
            sum[i + 1] = (sum[i] + g[x][i]) % mod;
        for (int i = l[x]; i <= k; ++i)
        {
            int a = max(0, i - r[x]), b = i - l[x];
            int f = (sum[b + 1] - sum[a] + mod) % mod;
            if (i == k)
                ans = (ans + f) % mod;
            if (x > 1)
                g[p[x]][i] = (g[p[x]][i] + f) % mod;
        }
    }
    cout << ans;
}
