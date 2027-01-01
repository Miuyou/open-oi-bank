#include <bits/stdc++.h>
using namespace std;
const int N = 12, mod = 1000000007;
int a[N][2], to[1 << N][2], f[1 << N], g[1 << N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    while (m--)
    {
        int u, v, c;
        cin >> u >> v >> c;
        a[u - 1][c] |= 1 << (v - 1);
    }
    int lim = 1 << n;
    for (int s = 0; s < lim; ++s)
    {
        for (int i = 0; i < n; ++i)
            if (s >> i & 1)
            {
                for (int c = 0; c < 2; ++c)
                    to[s][c] |= a[i][c];
            }
    }
    f[1] = 1;
    while (k--)
    {
        fill(g, g + lim, 0);
        for (int s = 0; s < lim; ++s)
        {
            for (int c = 0; c < 2; ++c)
            {
                int t = to[s][c];
                g[t] = (g[t] + f[s]) % mod;
            }
        }
        copy(g, g + lim, f);
    }
    int ans = 0;
    for (int i = 0; i < n; ++i)
        ans = (ans + f[1 << i]) % mod;
    cout << ans;
}
