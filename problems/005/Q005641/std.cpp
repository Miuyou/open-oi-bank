#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
bool join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
void init(int len)
{
    for (int i = 1; i <= len; ++i)
        fa[i] = i, sz[i] = 1;
}

struct edge
{
    int x, y, w, id;
} a[N];
bool cmp(edge x, edge y)
{
    return x.w < y.w;
}
void read()
{
    scanf("%d%d", &n, &m);
    init(n);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &a[i].x, &a[i].y, &a[i].w);
    }
    sort(a + 1, a + m + 1, cmp);
}

edge b[N];
int q, ans[N];
int main()
{
    read();
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d%d", &b[i].x, &b[i].y, &b[i].w);
        b[i].id = i;
    }
    sort(b + 1, b + q + 1, cmp);
    for (int l = 1, r, j = 1; l <= q; l = r)
    {
        r = l;
        while (r <= q && b[r].w == b[l].w)
            ++r;
        while (j <= m && a[j].w < b[l].w)
        {
            join(a[j].x, a[j].y);
            ++j;
        }
        for (int i = l; i < r; ++i)
            ans[b[i].id] = get(b[i].x) != get(b[i].y);
        while (j <= m && a[j].w == b[l].w)
        {
            join(a[j].x, a[j].y);
            ++j;
        }
        for (int i = l; i < r; ++i)
            ans[b[i].id] += get(b[i].x) != get(b[i].y);
    }
    for (int i = 1; i <= q; ++i)
        puts(ans[i] == 2 ? "ALL" : ans[i] ? "SOME"
                                          : "NONE");
}
