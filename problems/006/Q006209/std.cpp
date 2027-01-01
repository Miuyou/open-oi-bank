#include <bits/stdc++.h>
using namespace std;
const int N = 1600010, mod = 998244353;
int f[N], p[130010], cnt, m;
unordered_map<long long, int> mp;
long long s(long long x)
{
    x %= mod;
    return x * (x + 1) / 2 % mod;
}
long long sq(long long x)
{
    x %= mod;
    return x * (x + 1) % mod * (2 * x + 1) % mod * 166374059 % mod;
}
void init()
{
    f[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!f[i])
        {
            p[++cnt] = i;
            f[i] = i - 1;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            if (i % p[j] == 0)
            {
                f[i * p[j]] = f[i] * p[j];
                break;
            }
            f[i * p[j]] = f[i] * (p[j] - 1);
        }
    }
    for (int i = 1; i <= m; ++i)
        f[i] = (f[i - 1] + 1LL * i * i % mod * f[i]) % mod;
}
int get(long long n)
{
    if (n <= m)
        return f[n];
    if (mp.count(n))
        return mp[n];
    long long t = s(n) * s(n) % mod;
    for (long long l = 2, r; l <= n; l = r + 1)
    {
        r = n / (n / l);
        t = (t - (sq(r) - sq(l - 1)) * get(n / l)) % mod;
    }
    return mp[n] = (t + mod) % mod;
}
int main()
{
    long long n, ans = 0;
    cin >> n;
    m = pow(n, 2.0 / 3);
    init();
    for (long long i = 1, j; i <= n; i = j + 1)
    {
        j = n / (n / i);
        long long x = s(n / i);
        ans = (ans + x * x % mod * (get(j) - get(i - 1))) % mod;
    }
    cout << (ans + mod) % mod;
}
