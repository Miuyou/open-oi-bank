#include <bits/stdc++.h>
using namespace std;
const int N = 10000 + 10;
int a[N][2], id[N], ls[N], rs[N], low[N][2], high[N][2];
int sz[N];
long long sum[N][2];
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
    for (int j = 0; j < 2; ++j)
        sum[u][j] += sum[v][j];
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
    for (int j = 0; j < 2; ++j)
        sum[u][j] = a[u][j];
    pushup(u, ls[u]);
    pushup(u, rs[u]);
    return u;
}
long long coef[2], c;
long long query(int u)
{
    if (!u)
        return 0;
    long long mn = c, mx = c;
    for (int j = 0; j < 2; ++j)
    {
        long long l = coef[j] * low[u][j], r = coef[j] * high[u][j];
        mn += min(l, r);
        mx += max(l, r);
    }
    if (mx <= 0)
        return 0;
    if (mn >= 0)
        return coef[0] * sum[u][0] + coef[1] * sum[u][1] + c * sz[u];
    long long v = coef[0] * a[u][0] + coef[1] * a[u][1] + c;
    return max(0LL, v) + query(ls[u]) + query(rs[u]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &a[i][0], &a[i][1]);
        id[i] = i;
    }
    int root = build(1, n, 0);
    while (q--)
    {
        scanf("%lld%lld%lld", &coef[0], &coef[1], &c);
        printf("%lld\n", query(root));
    }
}
