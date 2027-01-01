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
int hi[N], cnt[N];
long long sum[N];
int main()
{
    int n, d, q;
    cin >> n >> d >> q;
    sieve(n);
    for (int x = 2; x <= n; ++x)
    {
        hi[x] = max(lp[x], hi[x / lp[x]]);
        cnt[x] = cnt[x - 1];
        sum[x] = sum[x - 1];
        if (hi[x] - lp[x] >= d)
        {
            ++cnt[x];
            sum[x] += x;
        }
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%d %lld\n", cnt[r] - cnt[l - 1], sum[r] - sum[l - 1]);
    }
}
