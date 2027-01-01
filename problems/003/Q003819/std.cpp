#include <bits/stdc++.h>
using namespace std;
const int N = 10005;
int p[N], mu[N], tot;
bool bad[N];
void sieve(int n)
{
    mu[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (!bad[i])
        {
            p[++tot] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= tot && p[j] <= n / i; ++j)
        {
            int v = p[j];
            bad[i * v] = true;
            if (i % v == 0)
            {
                mu[i * v] = 0;
                break;
            }
            mu[i * v] = -mu[i];
        }
    }
}
long long l[200005], r[200005];
int main()
{
    int q;
    long long v = 1;
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%lld%lld", &l[i], &r[i]);
        v = max(v, r[i]);
    }
    int h = 1;
    while (1LL * (h + 1) * (h + 1) * (h + 1) <= v)
        ++h;
    sieve(h);
    vector<long long> a;
    for (int b = 1; b <= h; ++b)
    {
        if (!mu[b])
            continue;
        long long t = 1LL * b * b * b;
        for (long long x = 1; x * x <= v / t; ++x)
            a.push_back(x * x * t);
    }
    sort(a.begin(), a.end());
    for (int i = 1; i <= q; ++i)
    {
        int ans = upper_bound(a.begin(), a.end(), r[i]) - lower_bound(a.begin(), a.end(), l[i]);
        printf("%d\n", ans);
    }
}
