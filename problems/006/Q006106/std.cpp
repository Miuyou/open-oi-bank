#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 998244353;
int f[N], e[N], pr[N], tot, inv[30];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    k %= mod;
    inv[1] = 1;
    for (int i = 2; i <= 20; ++i)
        inv[i] = mod - 1LL * (mod / i) * inv[mod % i] % mod;
    f[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (!e[i])
        {
            pr[++tot] = i;
            e[i] = 1;
            f[i] = k;
        }
        for (int j = 1; j <= tot && pr[j] <= n / i; ++j)
        {
            int x = i * pr[j];
            if (i % pr[j] == 0)
            {
                e[x] = e[i] + 1;
                f[x] = f[i] * (k + e[i]) % mod * inv[e[x]] % mod;
                break;
            }
            e[x] = 1;
            f[x] = f[i] * k % mod;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        ans = (ans + 1LL * f[i] * w) % mod;
    }
    cout << ans << '\n';
}
