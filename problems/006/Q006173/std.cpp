#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int p[N], cnt, m, mu[N], vis[N];
void init()
{
    mu[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!vis[i])
        {
            p[++cnt] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int t = p[j] * i;
            vis[t] = 1;
            if (i % p[j] == 0)
                break;
            mu[t] = -mu[i];
        }
    }
}
long long power(long long a, long long b)
{
    long long ans = 1;
    for (; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % mod;
        a = a * a % mod;
    }
    return ans;
}
long long v[N], ans[N];
int main()
{
    long long k;
    cin >> m >> k;
    init();
    for (int i = 1; i <= m; ++i)
        v[i] = power(i, k);
    for (int i = m; i; --i)
        v[i] -= v[i - 1];
    for (int i = 1; i <= m; ++i)
        if (mu[i])
            for (int j = 1; j <= m / i; ++j)
                ans[i * j] += mu[i] * v[j];
    for (int i = 1; i <= m; ++i)
        cout << (ans[i] % mod + mod) % mod << " ";
}
