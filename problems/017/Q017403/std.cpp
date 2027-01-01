#include <bits/stdc++.h>
using namespace std;
const int N = 256, mod = 998244353;
int f[N], g[N], cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    int lim = 1 << m;
    for (int s = 1; s < lim; ++s)
        cnt[s] = cnt[s >> 1] + (s & 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        for (int t = 0; t < lim; ++t)
        {
            g[t] = 0;
            if (cnt[t] != a)
                continue;
            for (int s = 0; s < lim; ++s)
            {
                int u = s & t, v = s | t;
                if ((u & (u << 1)) || cnt[v & ~(v << 1)] != b)
                    continue;
                g[t] += f[s];
                if (g[t] >= mod)
                    g[t] -= mod;
            }
        }
        copy(g, g + lim, f);
    }
    int ans = 0;
    for (int s = 0; s < lim; ++s)
        ans = (ans + f[s]) % mod;
    cout << ans;
}
