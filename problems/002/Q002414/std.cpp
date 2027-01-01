#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const int mod = 1000000007;
int w[210], k[210], f[N], g[N];
int main()
{
    int n;
    long long t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> w[i] >> l >> r;
        t -= 1LL * w[i] * l;
        k[i] = r - l;
    }
    if (t < 0)
    {
        cout << 0;
        return 0;
    }
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        long long d = 1LL * (k[i] + 1) * w[i];
        for (int j = 0; j <= t; ++j)
        {
            g[j] = f[j];
            if (j >= w[i])
                g[j] = (g[j] + g[j - w[i]]) % mod;
            if (j >= d)
                g[j] = (g[j] - f[j - d] + mod) % mod;
        }
        copy(g, g + t + 1, f);
    }
    cout << f[t];
}
