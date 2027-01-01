#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, mod = 1000000007;
int a[N], freq[N], mu[N];
ll fac[N], inv[N], f[N];
ll power(ll x, int y)
{
    ll z = 1;
    while (y)
    {
        if (y & 1)
            z = z * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return z;
}
ll choose(int n, int k)
{
    if (k > n)
        return 0;
    return fac[n] * inv[k] % mod * inv[n - k] % mod;
}
int main()
{
    int n, k, m = 1;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ++freq[a[i]];
        m = max(m, a[i]);
    }
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
    mu[1] = 1;
    ll all = 0;
    for (int d = 1; d <= m; ++d)
    {
        for (int j = d + d; j <= m; j += d)
            mu[j] -= mu[d];
        int c = 0;
        for (int j = d; j <= m; j += d)
            c += freq[j];
        ll add = mu[d] * choose(c, k - 1);
        all += add;
        for (int j = d; j <= m; j += d)
            f[j] += add;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << ((f[a[i]] - all) % mod + mod) % mod;
    }
    cout << "\n";
}
