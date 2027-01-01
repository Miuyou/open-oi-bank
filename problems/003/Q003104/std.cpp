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
long long ways(int d, int a, int b)
{
    if (abs(b - a) > d || (d + b - a) % 2)
        return 0;
    int x = (d + b - a) / 2;
    return (C(d, x) - C(d, x + a + 1) + mod) % mod;
}
int main()
{
    int n, q, t = 0, h = 0;
    cin >> n >> q;
    init(2 * n);
    long long ans = 1;
    while (q--)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        ans = ans * ways(u - t, h, v) % mod;
        t = u;
        h = v;
    }
    cout << ans * ways(2 * n - t, h, 0) % mod << "\n";
}
