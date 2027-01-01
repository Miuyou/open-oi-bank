#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 17, mod = 998244353;
int w[N], f[N], g[N];
int main()
{
    int b;
    cin >> b;
    int n = 1 << b;
    for (int i = 0; i < n; ++i)
        cin >> w[i];
    f[0] = w[0] % mod;
    for (int r = 1; r <= b; ++r)
    {
        copy(f, f + n, g);
        for (int j = 0; j < b; ++j)
        {
            for (int s = 0; s < n; ++s)
                if (s >> j & 1)
                {
                    g[s] += g[s ^ (1 << j)];
                    if (g[s] >= mod)
                        g[s] -= mod;
                }
        }
        for (int s = 1; s < n; ++s)
            if (__builtin_popcount((unsigned)s) == r)
            {
                f[s] = 1LL * g[s] * w[s] % mod;
            }
    }
    cout << f[n - 1] << '\n';
}
