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
Poly triangle(int n, int q)
{
    Poly v(n, 1);
    long long t = 1;
    for (int i = 1; i < n; ++i)
    {
        v[i] = v[i - 1] * t % mod;
        t = t * q % mod;
    }
    return v;
}
int main()
{
    int n, m, b, q;
    cin >> n >> m >> b >> q;
    Poly a(n);
    for (int &x : a)
        scanf("%d", &x);
    if (q == 0)
    {
        long long v = 0;
        for (int i = n - 1; i >= 0; --i)
            v = (v * b + a[i]) % mod;
        for (int i = 0; i < m; ++i)
            printf("%lld%c", i ? a[0] : v, i == m - 1 ? '\n' : ' ');
        return 0;
    }
    auto inv = triangle(max(n, m), power(q, mod - 2));
    long long t = 1;
    for (int i = 0; i < n; ++i)
    {
        a[i] = a[i] * t % mod * inv[i] % mod;
        t = t * b % mod;
    }
    reverse(a.begin(), a.end());
    auto c = mul(a, triangle(n + m - 1, q));
    for (int i = 0; i < m; ++i)
        printf("%lld%c", 1LL * c[n - 1 + i] * inv[i] % mod, i == m - 1 ? '\n' : ' ');
}
