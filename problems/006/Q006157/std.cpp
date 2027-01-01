#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int p[N], cnt, m, mn[N];
void init()
{
    for (int i = 2; i <= m; ++i)
    {
        if (!mn[i])
        {
            mn[i] = p[++cnt] = i;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int t = p[j] * i;
            mn[t] = p[j];
            if (i % p[j] == 0)
            {
                break;
            }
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
long long inv[N], coef[N], s[N];
int main()
{
    read();
    inv[1] = coef[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        inv[i] = (mod - mod / i * inv[mod % i] % mod) % mod;
        int prime = mn[i], x = i / prime;
        coef[i] = coef[x] * inv[prime] % mod;
        if (x % prime)
            coef[i] = coef[i] * (1 - prime) % mod;
    }
    long long ans = 0;
    while (q--)
    {
        int x;
        scanf("%d", &x);
        int k = a[x];
        for (int d : v[k])
        {
            if (on[x])
                s[d] -= k;
            long long t = s[d] % mod * k % mod * coef[d] % mod;
            ans = (ans + (on[x] ? -t : t)) % mod;
            if (!on[x])
                s[d] += k;
        }
        on[x] ^= 1;
        printf("%lld\n", (ans + mod) % mod);
    }
}
