#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long f[1000010], inv[1000010];
int l[200010], r[200010];
int main()
{
    long long n;
    int q, k = 0;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &l[i], &r[i]);
        k = max(k, r[i]);
    }
    inv[1] = f[0] = 1;
    for (int i = 1; i <= k; ++i)
    {
        if (i > 1)
            inv[i] = mod - mod / i * inv[mod % i] % mod;
        f[i] = (mod - f[i - 1]) * ((n - i) % mod) % mod * inv[i] % mod;
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", (f[r[i]] - (l[i] ? f[l[i] - 1] : 0) + mod) % mod);
}
