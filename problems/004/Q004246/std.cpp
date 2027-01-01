#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int w[3005], f[10005], g[10005];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        for (int j = k; j >= w[i]; --j)
            f[j] = (f[j] + f[j - w[i]]) % mod;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (w[i] == 0)
            g[k] = 1LL * f[k] * ((mod + 1) / 2) % mod;
        else
        {
            for (int j = 0; j <= k; ++j)
            {
                g[j] = f[j];
                if (j >= w[i])
                    g[j] = (g[j] - g[j - w[i]] + mod) % mod;
            }
        }
        cout << g[k] << (i == n ? '\n' : ' ');
    }
}
