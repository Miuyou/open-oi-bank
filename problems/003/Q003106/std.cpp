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
long long C(int n, int k)
{
    if (k < 0 || n < k)
        return 0;
    return fac[n] * inv[k] % mod * inv[n - k] % mod;
}
long long catalan(int n)
{
    return (C(2 * n, n) - C(2 * n, n + 1) + mod) % mod;
}
int n[200010], l[200010], r[200010];
long long s[1000010];
int main()
{
    int q, m = 0;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d%d", &n[i], &l[i], &r[i]);
        m = max(m, n[i]);
    }
    init(2 * m);
    for (int i = 0; i < m; ++i)
        s[i + 1] = (s[i] + catalan(i)) % mod;
    for (int i = 1; i <= q; ++i)
    {
        long long ans = 0;
        if (l[i] == 1)
        {
            ans = catalan(n[i] - 2);
            ++l[i];
        }
        if (l[i] <= r[i])
            ans += s[n[i] - l[i] + 1] - s[n[i] - r[i]];
        printf("%lld\n", (ans + mod) % mod);
    }
}
