#include <bits/stdc++.h>
using namespace std;
const int N = 30000 + 10;
int fa[N], sz[N], val[N], hist[N], top, bad, ans[N];
struct Edge
{
    int x, y, c;
} e[N];
struct Query
{
    int l, r, u, v, id, b;
} a[N];
pair<int, int> find(int x)
{
    int d = 0;
    while (fa[x] != x)
    {
        d ^= val[x];
        x = fa[x];
    }
    return {x, d};
}
void join(Edge t)
{
    auto [x, u] = find(t.x);
    auto [y, v] = find(t.y);
    int d = t.c ^ u ^ v;
    if (x == y)
    {
        bad += d;
        return;
    }
    if (sz[x] < sz[y])
        swap(x, y);
    hist[++top] = y;
    fa[y] = x;
    sz[x] += sz[y];
    val[y] = d;
}
void back(int cur, int old)
{
    while (top > cur)
    {
        int y = hist[top--];
        sz[fa[y]] -= sz[y];
        val[y] = 0;
        fa[y] = y;
    }
    bad = old;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    int len = sqrt(m);
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= m; ++i)
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].c);
    for (int i = 1; i <= q; ++i)
    {
        Query &t = a[i];
        scanf("%d%d%d%d", &t.l, &t.r, &t.u, &t.v);
        t.id = i;
        t.b = (t.l - 1) / len;
    }
    sort(a + 1, a + q + 1, [](Query x, Query y)
         {
        if(x.b!=y.b)return x.b<y.b;
        return x.r<y.r; });
    int p = 0;
    for (int i = 1; i <= q; ++i)
    {
        Query t = a[i];
        int end = min(m, (t.b + 1) * len);
        if (i == 1 || a[i - 1].b != t.b)
        {
            back(0, 0);
            p = end;
        }
        while (p < t.r)
            join(e[++p]);
        int cur = top, old = bad;
        for (int j = t.l; j <= min(t.r, end); ++j)
            join(e[j]);
        auto [x, u] = find(t.u);
        auto [y, v] = find(t.v);
        ans[t.id] = bad ? -1 : (x == y ? (u ^ v) : 2);
        back(cur, old);
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
