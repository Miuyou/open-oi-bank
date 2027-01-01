#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int d[N], f[18][N], a[18][N], b[18][N], p[N], m;
char s[N];
int join(int x, int y, int len)
{
    return (1LL * x * p[len] + y) % m;
}
void dfs(int x, int fa)
{
    f[0][x] = fa;
    d[x] = d[fa] + 1;
    a[0][x] = b[0][x] = (s[x] - '0') % m;
    for (int j = 1; (1 << j) <= d[x]; ++j)
    {
        int y = f[j - 1][x];
        f[j][x] = f[j - 1][y];
        a[j][x] = join(a[j - 1][x], a[j - 1][y], 1 << (j - 1));
        b[j][x] = join(b[j - 1][y], b[j - 1][x], 1 << (j - 1));
    }
    for (int y : v[x])
        dfs(y, x);
}
int lca(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (d[f[i][x]] >= d[y])
            x = f[i][x];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
    {
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    }
    return f[0][x];
}
int query(int x, int y)
{
    int z = lca(x, y), l = 0, r = 0, len = 0;
    for (int i = 17; i >= 0; --i)
    {
        if (d[f[i][x]] >= d[z])
        {
            l = join(l, a[i][x], 1 << i);
            x = f[i][x];
        }
        if (d[f[i][y]] >= d[z])
        {
            r = join(b[i][y], r, len);
            y = f[i][y];
            len += 1 << i;
        }
    }
    return join(join(l, a[0][z], 1), r, len);
}
int main()
{
    int n, q;
    cin >> n >> q >> m >> (s + 1);
    p[0] = 1 % m;
    for (int i = 1; i <= n; ++i)
        p[i] = 10LL * p[i - 1] % m;
    for (int i = 2; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        v[x].push_back(i);
    }
    dfs(1, 0);
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        printf("%d\n", query(x, y));
    }
}
