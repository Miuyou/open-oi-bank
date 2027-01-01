#include <bits/stdc++.h>
using namespace std;
const int N = 400 + 10;
const long long inf = 1LL << 60;
long long d[N][N];
int a[N], p[N];
long long ans[N][N];
bool cmp(int x, int y)
{
    return a[x] < a[y];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        for (int j = 1; j <= n; ++j)
            d[i][j] = (i == j ? 0 : inf);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        long long w;
        scanf("%d%d%lld", &x, &y, &w);
        d[x][y] = min(d[x][y], w);
    }
    for (int i = 1; i <= n; ++i)
    {
        p[i] = i;
        for (int j = 1; j <= n; ++j)
        {
            ans[i][j] = min(inf, d[i][j] + max(a[i], a[j]));
        }
    }
    sort(p + 1, p + n + 1, cmp);
    for (int t = 1; t <= n; ++t)
    {
        int k = p[t];
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
            {
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
                int w = max(max(a[i], a[j]), a[k]);
                ans[i][j] = min(ans[i][j], d[i][j] + w);
            }
        }
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        printf("%lld\n", ans[x][y] == inf ? -1 : ans[x][y]);
    }
}
