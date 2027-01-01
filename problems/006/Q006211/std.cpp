#include <bits/stdc++.h>
using namespace std;
const int N = 5000010, mod = 998244353;
int f[N], p[500010], cnt, m;
bool vis[N];
unordered_map<long long, int> mp;
void init()
{
    f[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!vis[i])
        {
            p[++cnt] = i;
            f[i] = (1LL * i * i - 1) % mod;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int t = p[j], x = i * t;
            vis[x] = 1;
            if (i % t == 0)
            {
                f[x] = 1LL * f[i] * t % mod * t % mod;
                break;
            }
            f[x] = 1LL * f[i] * f[t] % mod;
        }
    }
    for (int i = 2; i <= m; ++i)
        f[i] = (f[i] + f[i - 1]) % mod;
}
int get(long long n)
{
    if (n <= m)
        return f[n];
    if (mp.count(n))
        return mp[n];
    long long x = n % mod, t = x * (x + 1) % mod * (2 * x + 1) % mod * 166374059 % mod;
    for (long long i = 2, j; i <= n; i = j + 1)
    {
        j = n / (n / i);
        t = (t - (j - i + 1) % mod * get(n / i)) % mod;
    }
    return mp[n] = (t + mod) % mod;
}
int main()
{
    long long n;
    cin >> n;
    m = pow(n, 2.0 / 3);
    init();
    cout << get(n);
}
