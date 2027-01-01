#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long inv[1000010], d[1000010];
int l[200010], r[200010];
int main()
{
    long long a, b;
    int q, k = 0;
    cin >> a >> b >> q;
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &l[i], &r[i]);
        k = max(k, r[i]);
    }
    long long x = ((b - a) % mod + mod) % mod;
    d[0] = inv[1] = 1;
    d[1] = x;
    for (int i = 2; i <= k; ++i)
    {
        inv[i] = mod - mod / i * inv[mod % i] % mod;
        long long y = (a + b - i + 2) % mod;
        d[i] = ((x * d[i - 1] - y * d[i - 2]) % mod + mod) * inv[i] % mod;
    }
    for (int i = 1; i <= k; ++i)
        d[i] = (d[i] + d[i - 1]) % mod;
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", (d[r[i]] - (l[i] ? d[l[i] - 1] : 0) + mod) % mod);
}
