#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Query
{
    int x, y, d, id;
} a[N];
int fa[N], sz[N], ans[N];
bool cmp(Query x, Query y)
{
    return x.d > y.d;
}
int findRoot(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = findRoot(fa[x]);
}
void mergeSet(int x, int y)
{
    x = findRoot(x);
    y = findRoot(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d%d", &a[i].x, &a[i].y, &a[i].d);
        a[i].id = i;
    }
    sort(a + 1, a + q + 1, cmp);
    int p = n;
    for (int i = 1; i <= q; ++i)
    {
        for (; p >= a[i].d; --p)
            for (int j = 2 * p; j <= n; j += p)
                mergeSet(p, j);
        ans[a[i].id] = findRoot(a[i].x) == findRoot(a[i].y);
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
