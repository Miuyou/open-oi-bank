#include <bits/stdc++.h>
using namespace std;
const int N = 5010, mod = 998244353;
long long f[N], fac[N];
int main()
{
    int m, n = 0;
    cin >> m;
    f[0] = fac[0] = 1;
    for (int i = 1; i <= m; ++i)
    {
        int a;
        cin >> a;
        for (int j = n + 1; j <= n + a; ++j)
            fac[j] = fac[j - 1] * j % mod;
        n += a;
        for (int j = n; j >= a; --j)
            f[j] = (f[j] - fac[a] * f[j - a] % mod + mod) % mod;
    }
    long long ans = 0;
    for (int i = 0; i <= n; ++i)
        ans = (ans + f[i] * fac[n - i]) % mod;
    cout << ans;
}
