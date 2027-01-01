#include <bits/stdc++.h>
using namespace std;
const int N = 10000 + 10;
int a[N][2], id[N], ls[N], rs[N], low[N][2], high[N][2];
int sz[N], w[N];
long long sum[N];
void pushup(int u, int v)
{
    if (!v)
        return;
    for (int j = 0; j < 2; ++j)
    {
        low[u][j] = min(low[u][j], low[v][j]);
        high[u][j] = max(high[u][j], high[v][j]);
    }
    sz[u] += sz[v];
    sum[u] += sum[v];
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
    sz[u] = 1;
    sum[u] = w[u];
    pushup(u, ls[u]);
    pushup(u, rs[u]);
    return u;
}
int x[2], cnt;
long long inner, outer, ans;
long long sq(long long v)
{
    return v * v;
}
void query(int u)
{
    if (!u)
        return;
    long long nearDis = 0, farDis = 0;
    for (int j = 0; j < 2; ++j)
    {
        nearDis += sq(max({0, low[u][j] - x[j], x[j] - high[u][j]}));
        farDis += sq(max(abs(x[j] - low[u][j]), abs(x[j] - high[u][j])));
    }
    if (nearDis > outer || farDis < inner)
        return;
    if (nearDis >= inner && farDis <= outer)
    {
        cnt += sz[u];
        ans += sum[u];
        return;
    }
    long long d = sq(a[u][0] - x[0]) + sq(a[u][1] - x[1]);
    if (inner <= d && d <= outer)
    {
        ++cnt;
        ans += w[u];
    }
    query(ls[u]);
    query(rs[u]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d%d", &a[i][0], &a[i][1], &w[i]);
        id[i] = i;
    }
    int root = build(1, n, 0);
    while (q--)
    {
        int r, t;
        scanf("%d%d%d%d", &x[0], &x[1], &r, &t);
        inner = sq(r);
        outer = sq(t);
        cnt = 0;
        ans = 0;
        query(root);
        printf("%d %lld\n", cnt, ans);
    }
}
