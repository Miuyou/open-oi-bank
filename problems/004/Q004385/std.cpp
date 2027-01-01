#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 17;
const int mod = 1000000007;
int f[2][N];
int main()
{
    int n, t, u = 0;
    cin >> n >> t;
    int m = 2 << t;
    f[0][1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        fill(f[u ^ 1], f[u ^ 1] + m, 0);
        for (int s = 1; s < m; s += 2)
        {
            if (!f[u][s])
                continue;
            int x = s;
            if (w <= t)
                x |= (1LL * s << w) & (m - 1);
            f[u ^ 1][s] = (f[u ^ 1][s] + f[u][s]) % mod;
            f[u ^ 1][x] = (f[u ^ 1][x] + f[u][s]) % mod;
        }
        u ^= 1;
    }
    int ans = 0;
    for (int s = 1 << t; s < m; ++s)
        ans = (ans + f[u][s]) % mod;
    cout << ans;
}
