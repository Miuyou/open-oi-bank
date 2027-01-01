#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, fa[N], d[N], sz[N], son[N], top[N], dfn[N], tim;
vector<int> v[N];
void dfs(int x)
{
    d[x] = d[fa[x]] + 1;
    sz[x] = 1;
    for (int y : v[x])
    {
        dfs(y);
        sz[x] += sz[y];
        if (sz[y] > sz[son[x]])
            son[x] = y;
    }
}
void split(int x, int h)
{
    top[x] = h;
    dfn[x] = ++tim;
    if (son[x])
        split(son[x], h);
    for (int y : v[x])
    {
        if (y != son[x])
            split(y, y);
    }
}
int a[N];
set<int> pos[N];
bool has(int l, int r, int c)
{
    auto it = pos[c].lower_bound(l);
    return it != pos[c].end() && *it <= r;
}
bool query(int x, int y, int c)
{
    while (top[x] != top[y])
    {
        if (d[top[x]] < d[top[y]])
            swap(x, y);
        if (has(dfn[top[x]], dfn[x], c))
            return true;
        x = fa[top[x]];
    }
    if (d[x] > d[y])
        swap(x, y);
    return has(dfn[x], dfn[y], c);
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &fa[i]);
        v[fa[i]].push_back(i);
    }
    dfs(1);
    split(1, 1);
    for (int i = 1; i <= n; ++i)
        pos[a[i]].insert(dfn[i]);
    while (q--)
    {
        int op, x, y, c;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            scanf("%d", &c);
            pos[a[x]].erase(dfn[x]);
            a[x] = c;
            pos[c].insert(dfn[x]);
        }
        else
        {
            scanf("%d%d", &y, &c);
            printf("%d\n", query(x, y, c));
        }
    }
}
