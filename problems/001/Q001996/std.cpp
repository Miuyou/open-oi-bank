#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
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
int e[N], rest[N], f[N], cnt[N], sum[N];
int main()
{
    int n, q;
    cin >> n >> q;
    sieve(n);
    for (int x = 2; x <= n; ++x)
    {
        int d = lp[x], y = x / d;
        if (y % d == 0)
        {
            rest[x] = rest[y];
            e[x] = e[y] + 1;
        }
        else
        {
            rest[x] = y;
            e[x] = 1;
        }
        f[x] = gcd(e[x], f[rest[x]]);
        cnt[x] = cnt[x - 1] + (f[x] > 1);
        sum[x] = sum[x - 1] + f[x];
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%d %d\n", cnt[r] - cnt[l - 1], sum[r] - sum[l - 1]);
    }
}
