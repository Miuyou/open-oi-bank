#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
const long long inf = 1LL << 60;
long long x[N], y[N], a[N], f[N], g[N];
int m;
long long query(long long *t, int p)
{
    long long v = -inf;
    for (; p; p -= p & -p)
        v = max(v, t[p]);
    return v;
}
void add(long long *t, int p, long long v)
{
    for (; p <= m; p += p & -p)
        t[p] = max(t[p], v);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%lld", x + i, y + i);
        a[i] = y[i];
    }
    sort(a + 1, a + n + 1);
    m = unique(a + 1, a + n + 1) - a - 1;
    fill(f + 1, f + m + 1, -inf);
    fill(g + 1, g + m + 1, -inf);
    for (int i = 1; i <= n; ++i)
    {
        int j = lower_bound(a + 1, a + m + 1, y[i]) - a;
        int k = m + 1 - j;
        long long u = x[i] + y[i], v = x[i] - y[i];
        long long ans = min(u - query(f, j), v - query(g, k));
        printf("%lld%c", i == 1 ? -1LL : ans, i == n ? '\n' : ' ');
        add(f, j, u);
        add(g, k, v);
    }
}
