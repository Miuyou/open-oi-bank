#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
struct edge
{
    int x, y, w;
    bool operator<(const edge &t) const
    {
        return w < t.w;
    }
};
edge e[M];
int fa[N], sz[N];
void init(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
}
int find(int x)
{
    if (x == fa[x])
        return x;
    return fa[x] = find(fa[x]);
}
bool merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
int n, m, x[M], y[M], l[M], r[M];
bool check(bool worst)
{
    init(n);
    long long cost = 0, best = 0;
    for (int i = 1; i <= m; ++i)
    {
        int w = ((i < n) == worst ? r[i] : l[i]);
        e[i] = {x[i], y[i], w};
        if (i < n)
            cost += w;
    }
    sort(e + 1, e + m + 1);
    for (int i = 1; i <= m; ++i)
    {
        if (merge(e[i].x, e[i].y))
            best += e[i].w;
    }
    return cost == best;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d%d", &x[i], &y[i], &l[i], &r[i]);
    }
    if (check(true))
        puts("ALWAYS");
    else if (check(false))
        puts("SOMETIMES");
    else
        puts("NEVER");
}
