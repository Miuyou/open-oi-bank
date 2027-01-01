#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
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
int a[200005], e[N];
long long ways = 1;
void add(int x, int d)
{
    while (x > 1)
    {
        int t = lp[x];
        ways /= e[t] + 1;
        e[t] += d;
        ways *= e[t] + 1;
        x /= t;
    }
}
int main()
{
    int n, v = 1;
    long long k;
    scanf("%d%lld", &n, &k);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    long long total = 0;
    int l = 1, best = 0;
    for (int i = 1; i <= n; ++i)
    {
        add(a[i], 1);
        while (ways > k)
            add(a[l++], -1);
        total += i - l + 1;
        best = max(best, i - l + 1);
    }
    printf("%lld %d\n", total, best);
}
