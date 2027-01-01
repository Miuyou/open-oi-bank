#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
vector<long long> fac, inv;
void init(int n)
{
    fac.resize(n + 1);
    inv.resize(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
}
long long y[500005], pre[500005], suf[500005];
int main()
{
    int n;
    long long a, h, t;
    cin >> n >> a >> h >> t;
    for (int i = 0; i < n; ++i)
        scanf("%lld", &y[i]);
    init(n);
    t = (t - a + mod) * power(h, mod - 2) % mod;
    pre[0] = suf[n] = 1;
    for (int i = 0; i < n; ++i)
        pre[i + 1] = pre[i] * (t - i + mod) % mod;
    for (int i = n - 1; i >= 0; --i)
        suf[i] = suf[i + 1] * (t - i + mod) % mod;
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        long long v = y[i] * pre[i] % mod * suf[i + 1] % mod * inv[i] % mod * inv[n - 1 - i] % mod;
        if ((n - 1 - i) & 1)
            v = -v;
        ans = (ans + v) % mod;
    }
    cout << (ans + mod) % mod;
}
