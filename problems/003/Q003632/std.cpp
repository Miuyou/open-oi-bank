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
int w[N], id[N], best[N * 4];
int pick(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (w[x] != w[y])
        return w[x] > w[y] ? x : y;
    return min(x, y);
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        best[p] = id[l];
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    best[p] = pick(best[p * 2], best[p * 2 + 1]);
}
void change(int p, int l, int r, int x)
{
    if (l == r)
        return;
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x);
    else
        change(p * 2 + 1, mid + 1, r, x);
    best[p] = pick(best[p * 2], best[p * 2 + 1]);
}
int query(int p, int l, int r, int L, int R)
{
    if (L <= l && r <= R)
        return best[p];
    int mid = (l + r) / 2, ans = 0;
    if (L <= mid)
        ans = query(p * 2, l, mid, L, R);
    if (R > mid)
        ans = pick(ans, query(p * 2 + 1, mid + 1, r, L, R));
    return ans;
}
int solve(int x, int y)
{
    int ans = 0;
    while (top[x] != top[y])
    {
        if (d[top[x]] < d[top[y]])
            swap(x, y);
        ans = pick(ans, query(1, 1, n, dfn[top[x]], dfn[x]));
        x = fa[top[x]];
    }
    if (d[x] < d[y])
        swap(x, y);
    if (x != y)
        ans = pick(ans, query(1, 1, n, dfn[y] + 1, dfn[x]));
    return ans;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d%d", &fa[i], &w[i]);
        v[fa[i]].push_back(i);
    }
    dfs(1);
    split(1, 1);
    for (int i = 2; i <= n; ++i)
        id[dfn[i]] = i;
    build(1, 1, n);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            w[x] = y;
            change(1, 1, n, dfn[x]);
        }
        else
        {
            printf("%d\n", solve(x, y));
        }
    }
}
