#include <bits/stdc++.h>
using namespace std;
int mod;
using Poly = vector<int>;
int power(long long a, long long b)
{
    long long v = 1;
    while (b)
    {
        if (b & 1)
            v = v * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return v;
}
void ntt(Poly &a, bool inv)
{
    int n = a.size();
    for (int i = 1, j = 0; i < n; ++i)
    {
        int t = n >> 1;
        while (j & t)
        {
            j ^= t;
            t >>= 1;
        }
        j ^= t;
        if (i < j)
            swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1)
    {
        int h = len / 2, g = power(3, (mod - 1) / len);
        if (inv)
            g = power(g, mod - 2);
        for (int i = 0; i < n; i += len)
        {
            long long w = 1;
            for (int j = 0; j < h; ++j)
            {
                int u = a[i + j], v = a[i + j + h] * w % mod;
                a[i + j] = u + v < mod ? u + v : u + v - mod;
                a[i + j + h] = u >= v ? u - v : u - v + mod;
                w = w * g % mod;
            }
        }
    }
    if (inv)
    {
        long long t = power(n, mod - 2);
        for (int &x : a)
            x = x * t % mod;
    }
}
Poly mul(Poly a, Poly b)
{
    int m = a.size() + b.size() - 1, n = 1;
    while (n < m)
        n <<= 1;
    for (int &x : a)
        x %= mod;
    for (int &x : b)
        x %= mod;
    a.resize(n);
    b.resize(n);
    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < n; ++i)
        a[i] = 1LL * a[i] * b[i] % mod;
    ntt(a, true);
    a.resize(m);
    return a;
}
int main()
{
    const long long p = 998244353, q = 1004535809, r = 469762049;
    int n, m, h;
    cin >> n >> m >> h;
    Poly a(n), b(m);
    for (int &x : a)
        scanf("%d", &x);
    for (int &x : b)
        scanf("%d", &x);
    mod = p;
    auto x = mul(a, b);
    mod = q;
    auto y = mul(a, b);
    long long ip = power(p, q - 2);
    mod = r;
    auto z = mul(a, b);
    long long iq = power(p * q % r, r - 2);
    for (int i = 0; i < n + m - 1; ++i)
    {
        long long v = (y[i] - x[i] + q) * ip % q;
        long long t = x[i] + p * v;
        long long w = (z[i] - t % r + r) * iq % r;
        int ans = (t + (__int128)p * q * w) % h;
        printf("%d%c", ans, i == n + m - 2 ? '\n' : ' ');
    }
}
