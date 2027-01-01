#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long n, int m)
{
    long long s = 1 % m;
    for (a %= m; n; n >>= 1, a = a * a % m)
        if (n & 1)
            s = s * a % m;
    return s;
}
int f[200010], p, q;
long long unit(long long n, long long &c)
{
    long long s = 1;
    while (n)
    {
        s = s * power(f[q], n / q, q) % q * f[n % q] % q;
        n /= p;
        c += n;
    }
    return s;
}
long long get(long long n, long long k, int m)
{
    q = 1;
    while (m % p == 0)
    {
        q *= p;
        m /= p;
    }
    f[0] = 1;
    for (int i = 1; i <= q; ++i)
        f[i] = 1LL * f[i - 1] * (i % p ? i : 1) % q;
    long long a = 0, b = 0;
    long long x = unit(n, a), y = unit(k, b);
    y = y * unit(n - k, b) % q;
    return x * power(y, q - q / p - 1, q) % q * power(p, a - b, q) % q;
}
int main()
{
    long long n, k, ans = 0;
    int m;
    cin >> n >> k >> m;
    if (n - k + 1 < k)
    {
        cout << 0;
        return 0;
    }
    n = n - k + 1;
    int t = m;
    for (int i = 2; t > 1; ++i)
    {
        if (i > t / i)
            i = t;
        if (t % i)
            continue;
        p = i;
        long long v = get(n, k, t);
        int u = m / q;
        ans = (ans + v * power(u, q - q / i - 1, q) % q * u) % m;
        t /= q;
    }
    cout << ans;
}
