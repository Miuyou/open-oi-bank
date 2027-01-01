#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 998244353;
long long a[N], f[N], fac[65];
int cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];
    sort(a + 1, a + m + 1);
    long long ans = fac[n];
    for (int i = 1; i <= m; ++i)
    {
        cnt[i] = __builtin_popcountll(a[i]);
        f[i] = fac[cnt[i]];
        for (int j = 1; j < i; ++j)
        {
            if ((a[i] & a[j]) != a[j])
                continue;
            f[i] = (f[i] - f[j] * fac[cnt[i] - cnt[j]] % mod + mod) % mod;
        }
        ans = (ans - f[i] * fac[n - cnt[i]] % mod + mod) % mod;
    }
    cout << ans;
}
