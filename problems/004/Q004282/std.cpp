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
int main()
{
    int n;
    cin >> n;
    Poly a(n), b(n);
    for (int &x : a)
        scanf("%d", &x);
    for (int &x : b)
        scanf("%d", &x);
    long long w = power(3, (mod - 1) / (2 * n)), p = 1;
    for (int i = 0; i < n; ++i)
    {
        a[i] = a[i] * p % mod;
        b[i] = b[i] * p % mod;
        p = p * w % mod;
    }
    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < n; ++i)
        a[i] = 1LL * a[i] * b[i] % mod;
    ntt(a, true);
    p = 1;
    w = power(w, mod - 2);
    for (int i = 0; i < n; ++i)
    {
        printf("%lld%c", a[i] * p % mod, i == n - 1 ? '\n' : ' ');
        p = p * w % mod;
    }
}
