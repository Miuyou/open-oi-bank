#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, mod = 1000000007;
int cnt[N], mu[N];
ll sum[N], inv[N];
int main()
{
    int n, g = 0, m = 1;
    ll total = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, w;
        cin >> x >> w;
        g = gcd(g, x);
        m = max(m, x);
        ++cnt[x];
        sum[x] += w;
        total += w;
    }
    if (g > 1)
    {
        cout << -1 << "\n";
        return 0;
    }
    inv[1] = 1;
    for (int i = 2; i <= n; ++i)
        inv[i] = mod - mod / i * inv[mod % i] % mod;
    ll ans = sum[1] % mod * inv[n] % mod;
    mu[1] = 1;
    for (int d = 1; d <= m; ++d)
    {
        for (int j = d + d; j <= m; j += d)
            mu[j] -= mu[d];
        if (d == 1 || !mu[d])
            continue;
        int c = 0;
        ll s = 0;
        for (int j = d; j <= m; j += d)
        {
            c += cnt[j];
            s += sum[j];
        }
        ll v = (total - s) % mod * (inv[n - c] - inv[n]) % mod;
        ans = (ans - mu[d] * v) % mod;
    }
    cout << (ans + mod) % mod << "\n";
}
