#include <bits/stdc++.h>
using namespace std;
const int N = 25005;
long long f[N], g[N], s[N];
int b, c;
void solve(int l, int r, int x, int y)
{
    if (l > r)
        return;
    int m = (l + r) / 2, p = x;
    long long best = 1LL << 60;
    for (int j = max(x, m - b); j <= y && j < m; ++j)
    {
        long long v = f[j] + c + s[m - j];
        if (v < best)
            best = v, p = j;
    }
    g[m] = best;
    solve(l, m - 1, x, p);
    solve(m + 1, r, p, y);
}
int main()
{
    int n, t, m = 0;
    scanf("%d%d", &n, &t);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &b, &c);
        for (int j = 1; j <= b; ++j)
        {
            int x;
            scanf("%d", &x);
            s[j] = s[j - 1] + x;
        }
        int r = min(t, m + b);
        solve(1, r, 0, m);
        for (int j = 1; j <= m; ++j)
            g[j] = min(g[j], f[j]);
        for (int j = 1; j <= r; ++j)
            f[j] = g[j];
        m = r;
    }
    if (m < t)
        printf("-1");
    else
        printf("%lld", f[t]);
}
