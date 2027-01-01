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
int a[200005], s[200005], last[N], cnt[2];
int main()
{
    int n, v = 1;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    long long pos = 0, neg = 0;
    int l = 0, b = 0;
    cnt[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        s[i] = s[i - 1];
        while (x > 1)
        {
            int d = lp[x];
            b = max(b, last[d]);
            last[d] = i;
            s[i] ^= 1;
            x /= d;
        }
        while (l < b)
            --cnt[s[l++]];
        pos += cnt[s[i]];
        neg += cnt[s[i] ^ 1];
        ++cnt[s[i]];
    }
    printf("%lld %lld %lld\n", pos, neg, 1LL * n * (n + 1) / 2 - pos - neg);
}
