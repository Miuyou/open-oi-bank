#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
const int Q = 50000 + 10;
struct Point
{
    int x, y, v;
    bool operator<(const Point &p) const
    {
        return v < p.v;
    }
} a[N * N];
struct Query
{
    int x, y, u, v, k, id;
} ask[Q], tmp[Q];
int n, m, bit[N][N], ans[Q];
void add(int x, int y, int d)
{
    for (int i = x; i <= n; i += i & -i)
    {
        for (int j = y; j <= m; j += j & -j)
            bit[i][j] += d;
    }
}
int query(int x, int y)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
    {
        for (int j = y; j; j -= j & -j)
            s += bit[i][j];
    }
    return s;
}
void solve(int l, int r, int x, int y)
{
    if (x > y)
        return;
    if (l == r)
    {
        for (int i = x; i <= y; ++i)
            ans[ask[i].id] = a[l].v;
        return;
    }
    int mid = (l + r) / 2;
    for (int i = l; i <= mid; ++i)
        add(a[i].x, a[i].y, 1);
    int u = x, v = y;
    for (int i = x; i <= y; ++i)
    {
        auto t = ask[i];
        int c = query(t.u, t.v) - query(t.x - 1, t.v) - query(t.u, t.y - 1) + query(t.x - 1, t.y - 1);
        if (t.k <= c)
            tmp[u++] = t;
        else
        {
            t.k -= c;
            tmp[v--] = t;
        }
    }
    for (int i = l; i <= mid; ++i)
        add(a[i].x, a[i].y, -1);
    for (int i = x; i <= y; ++i)
        ask[i] = tmp[i];
    solve(l, mid, x, u - 1);
    solve(mid + 1, r, u, y);
}
int main()
{
    int q, tot = 0;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int v;
            scanf("%d", &v);
            a[++tot] = {i, j, v};
        }
    }
    sort(a + 1, a + tot + 1);
    for (int i = 1; i <= q; ++i)
    {
        auto &t = ask[i];
        scanf("%d%d%d%d%d", &t.x, &t.y, &t.u, &t.v, &t.k);
        t.id = i;
    }
    solve(1, tot, 1, q);
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
