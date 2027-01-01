#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 998244353;
int n, c[N], f[N], g[N];
int main()
{
    cin >> n;
    int m = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        c[x]++;
        m = max(m, x);
    }
    int best = 0, ans = 0;
    for (int i = 1; i <= m; ++i)
        if (c[i])
        {
            if (!f[i])
                g[i] = 1;
            f[i] += c[i];
            if (f[i] > best)
            {
                best = f[i];
                ans = 0;
            }
            if (f[i] == best)
                ans = (ans + g[i]) % mod;
            for (int j = i + i; j <= m; j += i)
                if (c[j])
                {
                    if (f[i] > f[j])
                    {
                        f[j] = f[i];
                        g[j] = 0;
                    }
                    if (f[i] == f[j])
                        g[j] = (g[j] + g[i]) % mod;
                }
        }
    cout << best << " " << ans;
}
