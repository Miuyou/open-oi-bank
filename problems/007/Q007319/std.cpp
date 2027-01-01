#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 17, P = 998244353;
int n, lim, a[18][N], cnt[N], inv[18], f[18], g[18];
int main()
{
    cin >> n;
    lim = 1 << n;
    for (int s = 1; s < lim; ++s)
    {
        cnt[s] = cnt[s >> 1] + (s & 1);
        int w;
        cin >> w;
        a[cnt[s]][s] = w % P;
    }
    inv[1] = 1;
    for (int i = 2; i <= n; ++i)
        inv[i] = P - 1LL * (P / i) * inv[P % i] % P;
    for (int b = 0; b < n; ++b)
    {
        for (int j = 1; j <= n; ++j)
        {
            for (int s = 0; s < lim; ++s)
            {
                if (s >> b & 1)
                {
                    a[j][s] += a[j][s ^ (1 << b)];
                    if (a[j][s] >= P)
                        a[j][s] -= P;
                }
            }
        }
    }
    int ans = 0;
    for (int s = 0; s < lim; ++s)
    {
        for (int j = 1; j <= n; ++j)
            f[j] = 1LL * j * a[j][s] % P;
        g[0] = 1;
        for (int k = 1; k <= n; ++k)
        {
            long long sum = 0;
            for (int j = 1; j <= k; ++j)
                sum = (sum + 1LL * f[j] * g[k - j]) % P;
            g[k] = sum * inv[k] % P;
        }
        if ((n - cnt[s]) & 1)
        {
            ans -= g[n];
            if (ans < 0)
                ans += P;
        }
        else
        {
            ans += g[n];
            if (ans >= P)
                ans -= P;
        }
    }
    cout << ans << '\n';
}
