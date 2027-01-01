#include <bits/stdc++.h>
using namespace std;
const int N = 360, M = 200010;
const long long inf = 1LL << 60;
int n, m, q, a[N], p[N];
long long d[N][N], ans[M];
struct ask
{
    int x, y, t, id;
} b[M];
bool cmp(int x, int y)
{
    return a[x] < a[y];
}
bool cmpq(ask x, ask y)
{
    return x.t < y.t;
}
int main()
{
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
        for (int j = 1; j <= n; ++j)
            if (i != j)
                d[i][j] = inf;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        d[x][y] = d[y][x] = w;
    }
    for (int i = 1; i <= q; ++i)
    {
        cin >> b[i].x >> b[i].y >> b[i].t;
        b[i].id = i;
    }
    sort(p + 1, p + n + 1, cmp);
    sort(b + 1, b + q + 1, cmpq);
    int r = 1;
    for (int z = 1; z <= q; ++z)
    {
        auto [x, y, t, id] = b[z];
        while (r <= n && a[p[r]] <= t)
        {
            int k = p[r++];
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        }
        ans[id] = a[x] <= t && a[y] <= t && d[x][y] < inf ? d[x][y] : -1;
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
