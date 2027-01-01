#include <bits/stdc++.h>
using namespace std;
const long long mod = 998244353;
int b, n, x, y, lim;
long long l, r, a[1 << 17];
long long power(long long a, long long e)
{
    long long v = 1;
    while (e)
    {
        if (e & 1)
            v = v * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return v;
}
void transform()
{
    for (int step = 1; step < lim; step <<= 1)
        for (int i = 0; i < lim; i += step * 2)
            for (int j = 0; j < step; ++j)
            {
                long long x = a[i + j], y = a[i + j + step];
                a[i + j] = (x + y) % mod;
                a[i + j + step] = (x - y + mod) % mod;
            }
}
int main()
{
    cin >> b >> n >> l >> r >> x >> y;
    lim = 1 << b;
    for (int i = 0; i < n; ++i)
    {
        int v;
        long long w;
        cin >> v >> w;
        a[v] = (a[v] + w) % mod;
    }
    transform();
    for (int i = 0; i < lim; ++i)
    {
        long long v = a[i];
        if (v == 1)
            a[i] = (r - l + 1) % mod;
        else
            a[i] = (power(v, r + 1) - power(v, l) + mod) % mod * power((v - 1 + mod) % mod, mod - 2) % mod;
    }
    transform();
    cout << a[x ^ y] * power(lim, mod - 2) % mod << '\n';
}
