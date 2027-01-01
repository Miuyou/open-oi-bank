#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int p[N], cnt, m, phi[N], mn[N];
void init()
{
    phi[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!mn[i])
        {
            mn[i] = p[++cnt] = i;
            phi[i] = i - 1;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int t = p[j] * i;
            mn[t] = p[j];
            if (i % p[j] == 0)
            {
                phi[t] = phi[i] * p[j];
                break;
            }
            phi[t] = phi[i] * (p[j] - 1);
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
long long w[N], s[N];
int main()
{
    read();
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &w[i]);
    long long ans = 0;
    while (q--)
    {
        int x;
        scanf("%d", &x);
        for (int d : v[a[x]])
        {
            if (on[x])
                s[d] -= w[x];
            long long t = s[d] % mod * w[x] % mod * phi[d] % mod;
            ans = (ans + (on[x] ? -t : t)) % mod;
            if (!on[x])
                s[d] += w[x];
        }
        on[x] ^= 1;
        printf("%lld\n", (ans + mod) % mod);
    }
}
