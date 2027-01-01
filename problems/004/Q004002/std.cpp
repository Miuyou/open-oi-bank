#include <bits/stdc++.h>
using namespace std;
const int N = 10000 + 10;
int a[N][2], id[N], ls[N], rs[N], low[N][2], high[N][2];
long long w[N], tag[N];
pair<long long, int> best[N];
void pushup(int u, int v)
{
    if (!v)
        return;
    for (int j = 0; j < 2; ++j)
    {
        low[u][j] = min(low[u][j], low[v][j]);
        high[u][j] = max(high[u][j], high[v][j]);
    }
    best[u] = max(best[u], best[v]);
}
int build(int l, int r, int d)
{
    if (l > r)
        return 0;
    sort(id + l, id + r + 1, [d](int x, int y)
         {
        if(a[x][d]!=a[y][d])return a[x][d]<a[y][d];
        if(a[x][d^1]!=a[y][d^1])return a[x][d^1]<a[y][d^1];
        return x<y; });
    int mid = (l + r) / 2, u = id[mid];
    ls[u] = build(l, mid - 1, d ^ 1);
    rs[u] = build(mid + 1, r, d ^ 1);
    for (int j = 0; j < 2; ++j)
        low[u][j] = high[u][j] = a[u][j];
    best[u] = {w[u], -u};
    pushup(u, ls[u]);
    pushup(u, rs[u]);
    return u;
}
int l[2], r[2], d;
void applyAdd(int u, long long v)
{
    if (!u)
        return;
    w[u] += v;
    tag[u] += v;
    best[u].first += v;
}
void modify(int u)
{
    if (!u)
        return;
    bool full = true, inside = true;
    for (int j = 0; j < 2; ++j)
    {
        if (high[u][j] < l[j] || r[j] < low[u][j])
            return;
        if (low[u][j] < l[j] || high[u][j] > r[j])
            full = false;
        if (a[u][j] < l[j] || a[u][j] > r[j])
            inside = false;
    }
    if (full)
    {
        applyAdd(u, d);
        return;
    }
    if (tag[u])
    {
        applyAdd(ls[u], tag[u]);
        applyAdd(rs[u], tag[u]);
        tag[u] = 0;
    }
    if (inside)
        w[u] += d;
    modify(ls[u]);
    modify(rs[u]);
    best[u] = {w[u], -u};
    if (ls[u])
        best[u] = max(best[u], best[ls[u]]);
    if (rs[u])
        best[u] = max(best[u], best[rs[u]]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d%lld", &a[i][0], &a[i][1], &w[i]);
        id[i] = i;
    }
    int root = build(1, n, 0);
    while (q--)
    {
        scanf("%d%d%d%d%d", &l[0], &l[1], &r[0], &r[1], &d);
        modify(root);
        printf("%d %lld\n", -best[root].second, best[root].first);
    }
}
