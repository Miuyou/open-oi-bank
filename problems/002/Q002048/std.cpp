#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
const int MOD = 1000000007;
int pos[N], lft, len;
long long sum[N];
long long prefix(long long t)
{
    if (t <= lft + len)
        return sum[t] % MOD;
    long long v = (t - lft) / len % MOD;
    int r = (t - lft) % len;
    return (sum[lft + r] + v * ((sum[lft + len] - sum[lft]) % MOD)) % MOD;
}
int main()
{
    int m, a, b, c, x, q;
    scanf("%d%d%d%d%d%d", &m, &a, &b, &c, &x, &q);
    fill(pos, pos + m, -1);
    int n = 0;
    while (pos[x] == -1)
    {
        pos[x] = n;
        sum[n + 1] = sum[n] + x;
        ++n;
        x = (1LL * a * x * x + 1LL * b * x + c) % m;
    }
    lft = pos[x];
    len = n - lft;
    while (q--)
    {
        long long l, r;
        scanf("%lld%lld", &l, &r);
        printf("%lld\n", (prefix(r + 1) - prefix(l) + MOD) % MOD);
    }
}
