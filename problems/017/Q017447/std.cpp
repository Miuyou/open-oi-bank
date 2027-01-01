#include <bits/stdc++.h>
using namespace std;
const int N = 2048, mod = 998244353;
int f[N], g[N], cnt[N];
bool must[10010];
int main()
{
    int n, d, k, m;
    cin >> n >> d >> k >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x;
        cin >> x;
        must[x] = 1;
    }
    int lim = 1 << (d - 1);
    for (int i = 1; i < lim; ++i)
        cnt[i] = cnt[i >> 1] + (i & 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int s = 0; s < lim; ++s)
            g[s] = 0;
        for (int s = 0; s < lim; ++s)
        {
            int x = (s << 1) & (lim - 1), y = ((s << 1) | 1) & (lim - 1);
            if (!must[i])
                g[x] = (g[x] + f[s]) % mod;
            if (cnt[s] < k)
                g[y] = (g[y] + f[s]) % mod;
        }
        copy(g, g + lim, f);
    }
    int ans = 0;
    for (int s = 0; s < lim; ++s)
        ans = (ans + f[s]) % mod;
    cout << ans;
}
