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
int t[200010], x[200010], cnt[N];
int main()
{
    int q, v = 0;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &t[i], &x[i]);
        v = max(v, x[i]);
    }
    sieve(v);
    int num = 0, kind = 0;
    for (int i = 1; i <= q; ++i)
    {
        for (int y = x[i]; y > 1; y /= lp[y])
        {
            int d = lp[y];
            num -= max(0, -cnt[d]);
            kind -= cnt[d] < 0;
            cnt[d] += t[i] == 1 ? 1 : -1;
            num += max(0, -cnt[d]);
            kind += cnt[d] < 0;
        }
        printf("%d %d\n", num, kind);
    }
}
