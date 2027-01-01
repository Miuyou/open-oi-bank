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
int main()
{
    int a, b, q;
    cin >> a >> b >> q;
    init(a + b);
    while (q--)
    {
        int t;
        scanf("%d", &t);
        long long ans = 0;
        if (!a || !b)
        {
            if (!t)
                ans = fac[a + b - 1];
        }
        else if (t > 0 && t % 2 == 0)
        {
            int k = t / 2;
            ans = fac[a] * fac[b] % mod * C(a - 1, k - 1) % mod * C(b - 1, k - 1) % mod;
            ans = ans * fac[k - 1] % mod * inv[k] % mod;
        }
        printf("%lld\n", ans);
    }
}
