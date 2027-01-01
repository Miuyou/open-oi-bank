#include <bits/stdc++.h>
using namespace std;
const int N = 210, K = 3010, mod = 1000000007;
int n, k, f[N][K];
long long fac[N];
int main()
{
    cin >> n >> k;
    fac[0] = f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        fac[i] = fac[i - 1] * i % mod;
        for (int j = i; j >= 1; --j)
        {
            for (int s = x; s < k; ++s)
            {
                f[j][s] += f[j - 1][s - x];
                if (f[j][s] >= mod)
                    f[j][s] -= mod;
            }
        }
    }
    long long last = fac[n];
    for (int t = 1; t <= n; ++t)
    {
        long long z = 0;
        for (int s = 0; s < k; ++s)
            z += f[t][s];
        z = z % mod * fac[t] % mod * fac[n - t] % mod;
        cout << (last - z + mod) % mod << " ";
        last = z;
    }
}
