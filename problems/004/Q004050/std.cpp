#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], sz[N];
int find(int x)
{
    while (fa[x] != x)
        x = fa[x];
    return x;
}
void init(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
}
struct Edge
{
    int x, y, l, r;
} e[N];
struct Record
{
    int y, low, r;
} hist[N];
int low[N], top;
void join(Edge t)
{
    int x = find(t.x), y = find(t.y);
    if (x == y)
    {
        hist[++top] = {0, 0, t.r};
        return;
    }
    if (sz[x] < sz[y])
        swap(x, y);
    hist[++top] = {y, low[x], t.r};
    fa[y] = x;
    sz[x] += sz[y];
    low[x] = min(low[x], low[y]);
}
void undo()
{
    Record t = hist[top--];
    if (!t.y)
        return;
    int x = fa[t.y];
    low[x] = t.low;
    sz[x] -= sz[t.y];
    fa[t.y] = t.y;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    init(n);
    for (int i = 1; i <= n; ++i)
        low[i] = i;
    for (int i = 1; i <= m; ++i)
        scanf("%d%d%d%d", &e[i].x, &e[i].y, &e[i].l, &e[i].r);
    sort(e + 1, e + m + 1, [](Edge a, Edge b)
         {
        if(a.l!=b.l)return a.l<b.l;
        return a.r>b.r; });
    int p = 1;
    for (int i = 1; i <= q; ++i)
    {
        while (top && hist[top].r < i)
            undo();
        while (p <= m && e[p].l == i)
            join(e[p++]);
        int x;
        scanf("%d", &x);
        x = find(x);
        printf("%d %d\n", sz[x], low[x]);
    }
}
