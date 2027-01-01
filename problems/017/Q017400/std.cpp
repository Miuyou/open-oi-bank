#include <bits/stdc++.h>
using namespace std;
const int N = 4010, mod = 998244353;
long long f[N], g[N], p[N];
int main()
{
    int n, k;
    cin >> n >> k;
    f[k] = p[0] = 1;
    for (int i = 1; i <= n; ++i)
        p[i] = p[i - 1] * 2 % mod;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int d, v;
        cin >> d >> v;
        long long s = 0;
        for (int j = 1; j < 2 * k; ++j)
        {
            s += f[j];
            g[j] = 0;
        }
        ans = (ans + s % mod * p[n - i + 1] % mod * v) % mod;
        for (int j = 1; j < 2 * k; ++j)
        {
            if (j > d)
                g[j - d] += f[j];
            if (j + d < 2 * k)
                g[j + d] += f[j];
        }
        for (int j = 1; j < 2 * k; ++j)
            f[j] = g[j] % mod;
    }
    cout << (ans + mod) % mod;
}
