#include <bits/stdc++.h>
using namespace std;
struct edge
{
    int x, l, r;
};
struct query
{
    int x, y, id;
};
bool cmp1(edge a, edge b)
{
    return a.x < b.x;
}
bool cmp2(query a, query b)
{
    return a.x < b.x;
}
int n, q, m, k, a[200005], t[200005], ans[200005];
edge e[200005];
query b[200005];
int pos(int y)
{
    return lower_bound(a + 1, a + k + 1, y) - a;
}
void add(int x, int v)
{
    for (; x <= k; x += x & -x)
        t[x] += v;
}
int sum(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += t[x];
    return s;
}
int main()
{
    cin >> n >> q;
    int u, v, x, y;
    scanf("%d%d", &u, &v);
    x = u;
    y = v;
    for (int i = 1; i <= n; ++i)
    {
        int s = u, h = v;
        if (i < n)
            scanf("%d%d", &s, &h);
        if (x == s)
            e[++m] = {x, min(y, h), max(y, h)};
        x = s;
        y = h;
    }
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &b[i].x, &b[i].y);
        b[i].id = i;
        a[i] = b[i].y;
    }
    sort(a + 1, a + q + 1);
    k = unique(a + 1, a + q + 1) - a - 1;
    sort(e + 1, e + m + 1, cmp1);
    sort(b + 1, b + q + 1, cmp2);
    for (int i = 1, j = 1; i <= q; ++i)
    {
        while (j <= m && e[j].x <= b[i].x)
        {
            add(pos(e[j].l), 1);
            add(pos(e[j].r), -1);
            ++j;
        }
        ans[b[i].id] = sum(pos(b[i].y)) % 2;
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
