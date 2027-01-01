#include <bits/stdc++.h>
using namespace std;
const int N = 50005;
long long f[N], g[N];
int w[N];
void solve(int l, int r, int a, int b)
{
    if (l > r)
        return;
    int m = (l + r) / 2, p = a;
    long long best = -(1LL << 60);
    for (int j = a; j <= b; ++j)
    {
        long long d = abs(m - j);
        long long v = f[j] - d * d * d;
        if (v > best)
            best = v, p = j;
    }
    g[m] = best + w[m];
    solve(l, m - 1, a, p);
    solve(m + 1, r, p, b);
}
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    for (int j = 1; j <= n; ++j)
        scanf("%lld", &f[j]);
    for (int i = 2; i <= m; ++i)
    {
        for (int j = 1; j <= n; ++j)
            scanf("%d", &w[j]);
        solve(1, n, 1, n);
        for (int j = 1; j <= n; ++j)
            f[j] = g[j];
    }
    printf("%lld", *max_element(f + 1, f + n + 1));
}
