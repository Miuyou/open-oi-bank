#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[110][3010], fac[110];
int main()
{
    int n, l, r, s = 0;
    cin >> n >> l >> r;
    f[0][0] = fac[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        s += a;
        fac[i] = 1LL * fac[i - 1] * i % mod;
        for (int j = i; j >= 1; --j)
            for (int t = a; t <= l; ++t)
                f[j][t] = (f[j][t] + f[j - 1][t - a]) % mod;
    }
    long long ans = 0;
    for (int j = 0; j <= n; ++j)
        for (int t = max(0, s - r); t <= l; ++t)
            ans = (ans + 1LL * f[j][t] * fac[j] % mod * fac[n - j]) % mod;
    cout << ans;
}
