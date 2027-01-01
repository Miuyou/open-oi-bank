#include <bits/stdc++.h>
using namespace std;
const int N = 1510, K = 91, mod = 998244353;
int n, a[N], b[N], f[2][K][K];
int count_ways(int h)
{
    if (h < 0)
        return 0;
    memset(f, 0, sizeof(f));
    f[0][0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int p = i & 1;
        for (int u = 0; u <= h; ++u)
            fill(f[p][u], f[p][u] + h + 1, 0);
        for (int u = 0; u <= h; ++u)
        {
            for (int v = u; v <= h; ++v)
            {
                int cnt = f[p ^ 1][u][v];
                if (!cnt)
                    continue;
                for (int x : {a[i], b[i]})
                {
                    int s = max(0, u + x), t = max(u, v + x);
                    if (t <= h)
                        f[p][s][t] = (f[p][s][t] + cnt) % mod;
                }
            }
        }
    }
    int ans = 0;
    for (int u = 0; u <= h; ++u)
    {
        for (int v = u; v <= h; ++v)
            ans = (ans + f[n & 1][u][v]) % mod;
    }
    return ans;
}
int main()
{
    int k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    cout << (count_ways(k) - count_ways(k - 1) + mod) % mod << "\n";
}
