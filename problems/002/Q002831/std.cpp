#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
const long long inf = 1LL << 60;
bool vis[N];
long long d[N];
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
int id[N];
long long x[N], y[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> y[i];
    init(n);
    while (m--)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        merge(u, v);
    }
    for (int i = 1; i <= n; ++i)
        id[i] = find(i);
    fill(d + 1, d + n + 1, inf);
    d[1] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int u = 0;
        for (int j = 1; j <= n; ++j)
        {
            if (!vis[j] && (!u || d[j] < d[u]))
                u = j;
        }
        vis[u] = true;
        for (int j = 1; j <= n; ++j)
        {
            if (vis[j])
                continue;
            long long w = abs(x[u] - x[j]) + abs(y[u] - y[j]);
            if (id[u] == id[j])
                w = 0;
            d[j] = min(d[j], w);
        }
    }
    sort(d + 2, d + n + 1);
    while (q--)
    {
        long long p;
        scanf("%lld", &p);
        int cnt = upper_bound(d + 2, d + n + 1, p) - (d + 2);
        printf("%d\n", n - cnt);
    }
}
