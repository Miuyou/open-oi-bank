#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, fa[18][N], dep[N];
vector<int> v[N];

const int M = 1900010;
int a[N], b[N], rt[N], cnt, m, ls[M], rs[M], c[M];
long long s[M];
int insert(int u, int l, int r, int x)
{
    int t = ++cnt;
    ls[t] = ls[u];
    rs[t] = rs[u];
    c[t] = c[u] + 1;
    s[t] = s[u] + x;
    if (l == r)
        return t;
    int mid = (l + r) / 2;
    if (x <= b[mid])
        ls[t] = insert(ls[u], l, mid, x);
    else
        rs[t] = insert(rs[u], mid + 1, r, x);
    return t;
}
void dfs(int x, int f)
{
    rt[x] = insert(rt[f], 1, m, a[x]);
    dep[x] = dep[f] + 1;
    fa[0][x] = f;
    for (int i = 1; i < 18; ++i)
        fa[i][x] = fa[i - 1][fa[i - 1][x]];
    for (int y : v[x])
        if (y != f)
            dfs(y, x);
}
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
}
int jump(int x, int k)
{
    for (int i = 0; i < 18; ++i)
        if (k >> i & 1)
            x = fa[i][x];
    return x;
}
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    x = jump(x, dep[x] - dep[y]);
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
        if (fa[i][x] != fa[i][y])
        {
            x = fa[i][x];
            y = fa[i][y];
        }
    return fa[0][x];
}

long long query(int l, int r, int x, int y, int z, int t, int k)
{
    if (l == r)
        return 1LL * b[l] * k;
    int mid = (l + r) / 2;
    int num = c[ls[x]] + c[ls[y]] - c[ls[z]] - c[ls[t]];
    if (k <= num)
        return query(l, mid, ls[x], ls[y], ls[z], ls[t], k);
    long long sum = s[ls[x]] + s[ls[y]] - s[ls[z]] - s[ls[t]];
    return sum + query(mid + 1, r, rs[x], rs[y], rs[z], rs[t], k - num);
}
int main()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1);
    m = unique(b + 1, b + n + 1) - b - 1;
    read();
    while (q--)
    {
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        int z = lca(x, y);
        printf("%lld\n", query(1, m, rt[x], rt[y], rt[z], rt[fa[0][z]], k));
    }
}
