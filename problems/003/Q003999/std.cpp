#include <bits/stdc++.h>
using namespace std;
const int N = 10000 + 10;
int a[N][2], id[N], ls[N], rs[N], low[N][2], high[N][2];
int group[N], same[N], mn[N];
void pushup(int u, int v)
{
    if (!v)
        return;
    for (int j = 0; j < 2; ++j)
    {
        low[u][j] = min(low[u][j], low[v][j]);
        high[u][j] = max(high[u][j], high[v][j]);
    }
    if (same[u] != same[v])
        same[u] = 0;
    mn[u] = min(mn[u], mn[v]);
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
    same[u] = group[u];
    mn[u] = u;
    pushup(u, ls[u]);
    pushup(u, rs[u]);
    return u;
}
int x[2], bad, who;
long long best;
long long sq(long long v)
{
    return v * v;
}
long long lower(int u)
{
    if (!u || same[u] == bad)
        return LLONG_MAX;
    long long s = 0;
    for (int j = 0; j < 2; ++j)
        s += sq(max({0, low[u][j] - x[j], x[j] - high[u][j]}));
    return s;
}
void query(int u)
{
    if (!u || same[u] == bad)
        return;
    long long d = lower(u);
    if (d > best || (d == best && mn[u] >= who))
        return;
    if (group[u] != bad)
    {
        d = sq(a[u][0] - x[0]) + sq(a[u][1] - x[1]);
        if (d < best || (d == best && u < who))
        {
            best = d;
            who = u;
        }
    }
    int l = ls[u], r = rs[u];
    if (lower(l) > lower(r))
        swap(l, r);
    query(l);
    query(r);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d%d", &a[i][0], &a[i][1], &group[i]);
        id[i] = i;
    }
    int root = build(1, n, 0);
    while (q--)
    {
        scanf("%d%d%d", &x[0], &x[1], &bad);
        best = LLONG_MAX;
        who = 0;
        query(root);
        if (who)
            printf("%d %lld\n", who, best);
        else
            printf("0 -1\n");
    }
}
