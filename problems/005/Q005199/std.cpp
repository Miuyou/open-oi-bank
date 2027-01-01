#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N], l[N], r[N], st[N], top, d[N], f[18][N];
void dfs(int x, int p)
{
    if (!x)
        return;
    d[x] = d[p] + 1;
    f[0][x] = p;
    for (int i = 1; i < 18; ++i)
        f[i][x] = f[i - 1][f[i - 1][x]];
    dfs(l[x], x);
    dfs(r[x], x);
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
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    return f[0][x];
}
int main()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        while (top && a[st[top]] >= a[i])
            l[i] = st[top--];
        if (top)
            r[st[top]] = i;
        st[++top] = i;
    }
    dfs(st[1], 0);
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int z = lca(x, y);
        printf("%d %d\n", z, a[z]);
    }
}
