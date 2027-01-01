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
                break;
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
int a[N], e[N];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    init();
    for (int i = 1; i <= n; ++i)
        for (int x = a[i]; x > 1; x /= mn[x])
            ++e[mn[x]];
    long long ans = 1, den = 1;
    k %= mod;
    for (int i = 1; i <= cnt; ++i)
        for (int j = 1; j <= e[p[i]]; ++j)
        {
            ans = ans * (k + j - 1) % mod;
            den = den * j % mod;
        }
    cout << ans * power(den, mod - 2) % mod;
}
