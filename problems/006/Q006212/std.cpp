#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
long long n, w[N], sum[N], pre[N];
int m, t, cnt, p[N], num[N], id1[N], id2[N];
bool f[N];
int id(long long x)
{
    return x <= m ? id1[x] : id2[n / x];
}
void init()
{
    for (int i = 2; i <= m; ++i)
        if (!f[i])
        {
            p[++cnt] = i;
            pre[cnt] = (pre[cnt - 1] + i) % mod;
            for (long long j = 1LL * i * i; j <= m; j += i)
                f[j] = 1;
        }
    for (long long l = 1, r; l <= n; l = r + 1)
    {
        long long x = n / l;
        r = n / x;
        w[++t] = x;
        if (x <= m)
            id1[x] = t;
        else
            id2[n / x] = t;
        num[t] = (x - 1) % mod;
        sum[t] = (x % mod * ((x + 1) % mod) % mod * ((mod + 1) / 2) - 1) % mod;
    }
    for (int i = 1; i <= cnt; ++i)
    {
        long long x = p[i];
        for (int j = 1; j <= t && w[j] >= x * x; ++j)
        {
            int k = id(w[j] / x);
            num[j] = (num[j] - num[k] + i - 1 + mod) % mod;
            sum[j] = (sum[j] - x * (sum[k] - pre[i - 1])) % mod;
        }
    }
}
// 只统计大于一且最小质因子大于第 k 个素数的数。
long long get(long long x, int k)
{
    if (x <= 1 || (k && x <= p[k]))
        return 0;
    int j = id(x);
    long long ans = (sum[j] - pre[k] + num[j] - k) % mod;
    for (int i = k + 1; i <= cnt && 1LL * p[i] * p[i] <= x; ++i)
    {
        long long a = p[i];
        for (int e = 1; a <= x / p[i]; ++e, a *= p[i])
        {
            ans = (ans + (p[i] + e) * get(x / a, i) + p[i] + e + 1) % mod;
        }
    }
    return (ans + mod) % mod;
}
int main()
{
    cin >> n;
    m = sqrt(n);
    init();
    cout << (get(n, 0) + 1) % mod;
}
