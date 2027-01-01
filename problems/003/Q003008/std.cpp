#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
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
int a[N], id[N], b[N], cnt[N], tree[N * 4], base = 1, mod;
void change(int x, int sign)
{
    while (x > 1)
    {
        int v = lp[x];
        while (x % v == 0)
        {
            x /= v;
            cnt[v] += sign;
        }
        int i = base + v;
        tree[i] = cnt[v] ? 1LL * (v - 1) * power(v, cnt[v] - 1, mod) % mod : 1 % mod;
        for (i /= 2; i; i /= 2)
            tree[i] = 1LL * tree[i * 2] * tree[i * 2 + 1] % mod;
    }
}
int main()
{
    int n, q, v = 1;
    scanf("%d%d%d", &n, &q, &mod);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &id[i], &b[i]);
        v = max(v, b[i]);
    }
    sieve(v);
    while (base <= v)
        base *= 2;
    fill(tree + 1, tree + 2 * base, 1 % mod);
    for (int i = 1; i <= n; ++i)
        change(a[i], 1);
    for (int i = 1; i <= q; ++i)
    {
        change(a[id[i]], -1);
        a[id[i]] = b[i];
        change(b[i], 1);
        printf("%d\n", tree[1]);
    }
}
