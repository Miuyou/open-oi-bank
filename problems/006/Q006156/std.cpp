#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int p[N], cnt, m, mu[N], mn[N];
void init()
{
    mu[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!mn[i])
        {
            mn[i] = p[++cnt] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int t = p[j] * i;
            mn[t] = p[j];
            if (i % p[j] == 0)
            {
                break;
            }
            mu[t] = -mu[i];
        }
    }
}
vector<int> v[N];
void build()
{
    for (int i = 1; i <= m; ++i)
        for (int j = i; j <= m; j += i)
            v[j].push_back(i);
}
int n, q, a[N];
bool on[N];
void read()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        m = max(m, a[i]);
    }
    init();
    build();
}
long long w[N], s[N], f[N];
int main()
{
    read();
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &w[i]);
        w[i] %= mod;
    }
    long long ans = 0;
    while (q--)
    {
        int x;
        scanf("%d", &x);
        for (int d : v[a[x]])
            if (mu[d])
            {
                if (on[x])
                {
                    s[d] = (s[d] - w[x] + mod) % mod;
                    f[d] = (f[d] - s[d] * w[x]) % mod;
                }
                ans = (ans + (on[x] ? -1 : 1) * mu[d] * f[d] * w[x]) % mod;
                if (!on[x])
                {
                    f[d] = (f[d] + s[d] * w[x]) % mod;
                    s[d] = (s[d] + w[x]) % mod;
                }
            }
        on[x] ^= 1;
        printf("%lld\n", (ans + mod) % mod);
    }
}
