#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, r, son[N][2], fa[18][N], d[N], l[N], h[N], p[N], tot, c[N];
void dfs(int x, int f)
{
    if (!x)
        return;
    d[x] = d[f] + 1;
    fa[0][x] = f;
    for (int i = 1; i < 18; ++i)
        fa[i][x] = fa[i - 1][fa[i - 1][x]];
    l[x] = tot + 1;
    dfs(son[x][0], x);
    p[x] = ++tot;
    dfs(son[x][1], x);
    h[x] = tot;
}
int lca(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (d[fa[i][x]] >= d[y])
            x = fa[i][x];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
    {
        if (fa[i][x] != fa[i][y])
        {
            x = fa[i][x];
            y = fa[i][y];
        }
    }
    return fa[0][x];
}
void change(int x)
{
    for (; x <= n; x += x & -x)
        c[x] ^= 1;
}
int sum(int x)
{
    int t = 0;
    for (; x; x -= x & -x)
        t ^= c[x];
    return t;
}
int main()
{
    cin >> n >> q >> r;
    for (int i = 1; i <= n; ++i)
        cin >> son[i][0] >> son[i][1];
    dfs(r, 0);
    while (q--)
    {
        int x, y, z;
        cin >> x >> y >> z;
        change(l[x]);
        change(h[x] + 1);
        if (p[y] > p[z])
            swap(y, z);
        if (sum(p[lca(y, z)]))
            swap(y, z);
        cout << y << "\n";
    }
}
