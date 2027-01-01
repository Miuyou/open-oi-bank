#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, fa[18][N], dep[N];
long long a[N];
vector<int> v[N];
void dfs(int x, int f)
{
    dep[x] = dep[f] + 1;
    fa[0][x] = f;
    for (int i = 1; i < 18; ++i)
        fa[i][x] = fa[i - 1][fa[i - 1][x]];
    for (int y : v[x])
        if (y != f)
        {
            dfs(y, x);
            a[x] += a[y];
        }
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

int main()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    read();
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x == y)
        {
            printf("%lld\n", a[1]);
            continue;
        }
        if (dep[x] < dep[y])
            swap(x, y);
        int d = dep[x] + dep[y] - 2 * dep[lca(x, y)];
        if (d % 2)
        {
            puts("0");
            continue;
        }
        int t = jump(x, d / 2 - 1);
        if (dep[x] == dep[y])
            printf("%lld\n", a[1] - a[t] - a[jump(y, d / 2 - 1)]);
        else
            printf("%lld\n", a[fa[0][t]] - a[t]);
    }
}
