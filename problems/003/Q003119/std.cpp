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
int a[26];
long long f[4010], g[4010];
int main()
{
    string s;
    int k;
    cin >> s >> k;
    int n = s.size(), m = 0;
    init(n);
    for (char x : s)
        ++a[x - 'a'];
    f[0] = 1;
    for (int c : a)
    {
        if (!c)
            continue;
        fill(g, g + m + c + 1, 0);
        for (int j = 0; j < c; ++j)
        {
            long long w = C(c - 1, j);
            for (int b = 0; b <= m; ++b)
                g[b + c - j] = (g[b + c - j] + f[b] * w % mod * C(b + c - j, c - j)) % mod;
        }
        m += c;
        copy(g, g + m + 1, f);
    }
    long long ans = 0;
    for (int i = k; i < n; ++i)
    {
        long long t = C(i, k) * f[n - i] % mod;
        ans += (i - k) % 2 ? -t : t;
    }
    cout << (ans % mod + mod) % mod << "\n";
}
