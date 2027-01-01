#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 998244353;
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
int main()
{
    long long a, b, c;
    cin >> a >> b >> c;
    long long t = min({a, b, c});
    m = sqrt(t);
    while (1LL * (m + 1) * (m + 1) <= t)
        ++m;
    while (1LL * m * m > t)
        --m;
    init();
    long long ans = 0;
    for (long long i = 1; i <= m; ++i)
        if (mu[i])
        {
            long long d = i * i;
            ans = (ans + mu[i] * (a / d % mod) % mod * (b / d % mod) % mod * (c / d % mod)) % mod;
        }
    cout << (ans + mod) % mod;
}
