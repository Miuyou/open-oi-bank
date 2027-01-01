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
int main()
{
    int n, q;
    cin >> n >> q;
    init(2 * n);
    while (q--)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        int t = abs(v - u) - 1;
        if (t % 2)
            puts("0");
        else
            printf("%lld\n", catalan(t / 2) * catalan(n - 1 - t / 2) % mod);
    }
}
