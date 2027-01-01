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
long long get(int n, int d)
{
    long long k = (n - 1) / d;
    return (k * n - k * (k + 1) / 2 * d) % mod;
}
int main()
{
    int n, w;
    cin >> n >> w;
    m = min(n, w);
    init();
    long long ans = 1LL * (n - 1) * w + 1LL * (w - 1) * n;
    for (int i = 1; i <= m; ++i)
        if (mu[i])
            ans = (ans + 2 * mu[i] * get(n, i) * get(w, i)) % mod;
    cout << (ans + mod) % mod;
}
