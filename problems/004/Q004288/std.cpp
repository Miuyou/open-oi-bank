#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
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
    if (min(a.size(), b.size()) <= 16)
    {
        Poly c(m);
        for (int i = 0; i < (int)a.size(); ++i)
            for (int j = 0; j < (int)b.size(); ++j)
                c[i + j] = (c[i + j] + 1LL * a[i] * b[j]) % mod;
        return c;
    }
    while (n < m)
        n <<= 1;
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
Poly inverse(const Poly &a, int n)
{
    Poly b = {power(a[0], mod - 2)};
    while ((int)b.size() < n)
    {
        int t = min(n, 2 * (int)b.size());
        Poly c(a.begin(), a.begin() + min(t, (int)a.size()));
        c = mul(c, b);
        c.resize(t);
        c[0] = (2 - c[0] + mod) % mod;
        for (int i = 1; i < t; ++i)
            c[i] = (mod - c[i]) % mod;
        b = mul(b, c);
        b.resize(t);
    }
    return b;
}
Poly logarithm(const Poly &a, int n)
{
    Poly d(n);
    for (int i = 1; i < n && i < (int)a.size(); ++i)
        d[i - 1] = 1LL * a[i] * i % mod;
    Poly c = mul(d, inverse(a, n)), b(n), inv(n + 1);
    inv[1] = 1;
    for (int i = 1; i < n; ++i)
    {
        if (i > 1)
            inv[i] = mod - 1LL * (mod / i) * inv[mod % i] % mod;
        b[i] = 1LL * c[i - 1] * inv[i] % mod;
    }
    return b;
}
Poly exponential(const Poly &a, int n)
{
    Poly b = {1};
    while ((int)b.size() < n)
    {
        int t = min(n, 2 * (int)b.size());
        Poly c = logarithm(b, t);
        for (int i = 0; i < t; ++i)
            c[i] = (a[i] - c[i] + mod) % mod;
        c[0] = 1;
        b = mul(b, c);
        b.resize(t);
    }
    return b;
}
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    Poly a(n), ans(n);
    for (int &x : a)
        scanf("%d", &x);
    int t = 0;
    while (t < n && !a[t])
        ++t;
    if (k == 0)
        ans[0] = 1;
    else if (t < n && t <= (n - 1) / k)
    {
        int shift = t * k, m = n - shift;
        long long inv = power(a[t], mod - 2), z = power(a[t], k);
        Poly b(m);
        for (int i = 0; i < m; ++i)
            b[i] = a[t + i] * inv % mod;
        auto c = logarithm(b, m);
        for (int &x : c)
            x = x * (k % mod) % mod;
        c = exponential(c, m);
        for (int i = 0; i < m; ++i)
            ans[shift + i] = c[i] * z % mod;
    }
    for (int i = 0; i < n; ++i)
        printf("%d%c", ans[i], i == n - 1 ? '\n' : ' ');
}
