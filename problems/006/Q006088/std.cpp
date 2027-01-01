#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long z = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            z = z * a % m;
        a = a * a % m;
    }
    return z;
}
const int N = 200010;
long long f[N], g[N], p;
void init()
{
    f[0] = 1;
    for (int i = 1; i < p; ++i)
        f[i] = f[i - 1] * i % p;
    g[p - 1] = power(f[p - 1], p - 2, p);
    for (int i = p - 1; i; --i)
        g[i - 1] = g[i] * i % p;
}
long long C(long long a, long long b)
{
    long long z = 1;
    while (b)
    {
        int x = a % p, y = b % p;
        if (x < y)
            return 0;
        z = z * f[x] % p * g[y] % p * g[x - y] % p;
        a /= p;
        b /= p;
    }
    return z;
}
int main()
{
    int q;
    cin >> p >> q;
    init();
    while (q--)
    {
        long long n, a, b;
        cin >> n >> a >> b;
        if (a + b > n)
            cout << 0 << '\n';
        else
            cout << C(n, a) * C(n - a, b) % p << '\n';
    }
}
