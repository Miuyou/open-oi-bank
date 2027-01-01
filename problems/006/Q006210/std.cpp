#include <bits/stdc++.h>
using namespace std;
const int N = 5000010;
int m, p[500010], cnt, f[N];
bool v[N];
unordered_map<long long, long long> mp;
void init()
{
    f[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!v[i])
        {
            p[++cnt] = i;
            f[i] = -1;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int x = i * p[j];
            v[x] = 1;
            if (i % p[j] == 0)
                break;
            f[x] = -f[i];
        }
    }
    for (int i = 1; i <= m; ++i)
        f[i] += f[i - 1];
}
long long get(long long n)
{
    if (n <= m)
        return f[n];
    if (mp.count(n))
        return mp[n];
    long long ans = 1;
    for (long long l = 2, r; l <= n; l = r + 1)
    {
        r = n / (n / l);
        ans -= (r - l + 1) * get(n / l);
    }
    return mp[n] = ans;
}
int main()
{
    long long n, ans = 0;
    cin >> n;
    m = pow(n, 2.0 / 3);
    init();
    const int mod = 998244353;
    for (long long l = 1, r; l <= n; l = r + 1)
    {
        long long x = n / l;
        r = n / x;
        x %= mod;
        ans = (ans + x * x % mod * x % mod * ((get(r) - get(l - 1)) % mod)) % mod;
    }
    cout << (ans + mod) % mod;
}
