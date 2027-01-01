#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
int l[N], r[N], inv[N], sum[N];
int main()
{
    int q, p, k = 0;
    long long n;
    scanf("%lld%d%d", &n, &q, &p);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &l[i], &r[i]);
        k = max(k, r[i]);
    }
    long long x = 1;
    for (int i = 1; i <= k; ++i)
        x = x * i % p;
    inv[k] = power(x, p - 2, p);
    for (int i = k; i; --i)
        inv[i - 1] = 1LL * inv[i] * i % p;
    sum[0] = 1;
    x = 1;
    for (int i = 1; i <= k; ++i)
    {
        if (i <= n)
            x = x * ((n - i + 1) % p) % p;
        else
            x = 0;
        sum[i] = (sum[i - 1] + x * inv[i]) % p;
    }
    for (int i = 1; i <= q; ++i)
    {
        int a = l[i] ? sum[l[i] - 1] : 0;
        printf("%d\n", (sum[r[i]] - a + p) % p);
    }
}
