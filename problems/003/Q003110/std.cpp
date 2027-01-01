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
int c[10];
long long sum(int m)
{
    if (!m)
        return 0;
    long long v = 0, t = fac[m - 1], w = 0;
    for (int i = 0; i < 10; ++i)
    {
        v += i * c[i];
        t = t * inv[c[i]] % mod;
    }
    for (int i = 1; i <= m; ++i)
        w = (w * 10 + 1) % mod;
    return v * t % mod * w % mod;
}
int main()
{
    string s;
    cin >> s;
    int n = s.size();
    init(n);
    for (char x : s)
        ++c[x - '0'];
    long long ans = sum(n);
    if (c[0])
    {
        --c[0];
        ans -= sum(n - 1);
    }
    cout << (ans + mod) % mod << "\n";
}
