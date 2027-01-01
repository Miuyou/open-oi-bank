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
int cnt[1000010];
int main()
{
    int c, n = 0, g = 0;
    vector<int> a;
    cin >> c;
    for (int i = 1; i <= c; ++i)
    {
        int x;
        scanf("%d", &x);
        if (x)
        {
            a.push_back(x);
            n += x;
            g = gcd(g, x);
        }
    }
    init(n);
    for (int j = 0; j < n; ++j)
        ++cnt[n / gcd(n, j)];
    long long ans = 0;
    for (int d = 1; d <= g; ++d)
        if (g % d == 0)
        {
            long long w = fac[n / d];
            for (int x : a)
                w = w * inv[x / d] % mod;
            ans = (ans + w * cnt[d]) % mod;
        }
    cout << ans * power(n, mod - 2) % mod << "\n";
}
