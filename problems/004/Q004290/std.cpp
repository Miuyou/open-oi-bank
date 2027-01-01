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
int x[100005];
Poly product(int l, int r)
{
    if (l == r)
        return {1, (mod - x[l]) % mod};
    int mid = (l + r) / 2;
    return mul(product(l, mid), product(mid + 1, r));
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &x[i]);
    Poly f = product(1, n), d(k);
    for (int i = 1; i <= min(n, k); ++i)
        d[i - 1] = 1LL * (mod - f[i]) * i % mod;
    auto ans = mul(d, inverse(f, k));
    for (int i = 0; i < k; ++i)
        printf("%d%c", ans[i], i == k - 1 ? '\n' : ' ');
}
