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
int a[200005], b[N], s[200005], cnt[2];
int main()
{
    int n, l, r, v = 1;
    scanf("%d%d%d", &n, &l, &r);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    for (int i = 2; i <= v; ++i)
        b[i] = b[i / lp[i]] ^ 1;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        s[i] = s[i - 1] ^ b[a[i]];
        if (i >= l)
            ++cnt[s[i - l]];
        if (i > r)
            --cnt[s[i - r - 1]];
        ans += cnt[s[i]];
    }
    printf("%lld\n", ans);
}
