#include <bits/stdc++.h>
using namespace std;
const int N = 5000010, mod = 998244353;
int f[N], p[500010], cnt, m;
unordered_map<long long, int> mp;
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
            int x = p[j] * i;
            if (i % p[j] == 0)
            {
                f[x] = f[i] * p[j];
                break;
            }
            f[x] = f[i] * (p[j] - 1);
        }
    }
    for (int i = 1; i <= m; ++i)
        f[i] = (f[i] + f[i - 1]) % mod;
}
int get(long long n)
{
    if (n <= m)
        return f[n];
    if (mp.count(n))
        return mp[n];
    long long ans = n % mod * ((n + 1) % mod) % mod * ((mod + 1) / 2) % mod;
    for (long long i = 2, j; i <= n; i = j + 1)
    {
        j = n / (n / i);
        ans = (ans - (j - i + 1) % mod * get(n / i)) % mod;
    }
    return mp[n] = (ans + mod) % mod;
}
int main()
{
    long long n;
    cin >> n;
    m = pow(n, 2.0 / 3);
    init();
    cout << get(n);
}
