#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
const int mod = 1000000007;
long long n, v[N * 2], cnt[N * 2], sum[N * 2];
int s, tot, small[N], big[N];
int id(long long x)
{
    return x <= s ? small[x] : big[n / x];
}
int main()
{
    cin >> n;
    while (1ll * (s + 1) * (s + 1) <= n)
        ++s;
    for (long long l = 1, r; l <= n; l = r + 1)
    {
        long long x = n / l;
        r = n / x;
        v[++tot] = x;
        if (x <= s)
            small[x] = tot;
        else
            big[n / x] = tot;
        cnt[tot] = x - 1;
        sum[tot] = (x % mod * ((x + 1) % mod) % mod * 500000004 + mod - 1) % mod;
    }
    long long ans = 0;
    for (int p = 2; p <= s; ++p)
    {
        int k = id(p - 1);
        if (cnt[id(p)] == cnt[k])
            continue;
        for (int i = 1; i <= tot && v[i] >= 1ll * p * p; ++i)
        {
            int j = id(v[i] / p);
            long long c = cnt[j] - cnt[k];
            long long t = (sum[j] - sum[k] + mod) % mod;
            if (i == 1)
                ans = (ans + p * c + t) % mod;
            cnt[i] -= c;
            sum[i] = (sum[i] - p * t % mod + mod) % mod;
        }
    }
    cout << (ans + cnt[1] + sum[1]) % mod;
}
