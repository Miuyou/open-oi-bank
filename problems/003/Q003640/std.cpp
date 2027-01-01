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
int a[N], b[N], mx[N * 4], cnt[N * 4], tag[N * 4];
void build(int p, int l, int r)
{
    cnt[p] = r - l + 1;
    if (l == r)
        return;
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
}
void add(int p, int l, int r, int L, int R, int w)
{
    if (L <= l && r <= R)
    {
        mx[p] += w;
        tag[p] += w;
        return;
    }
    int mid = (l + r) / 2;
    if (L <= mid)
        add(p * 2, l, mid, L, R, w);
    if (R > mid)
        add(p * 2 + 1, mid + 1, r, L, R, w);
    int t = max(mx[p * 2], mx[p * 2 + 1]);
    mx[p] = t + tag[p];
    cnt[p] = 0;
    if (mx[p * 2] == t)
        cnt[p] += cnt[p * 2];
    if (mx[p * 2 + 1] == t)
        cnt[p] += cnt[p * 2 + 1];
}
void change(int x, int y, int w)
{
    while (top[x] != top[y])
    {
        if (d[top[x]] < d[top[y]])
            swap(x, y);
        add(1, 1, n, dfn[top[x]], dfn[x], w);
        x = fa[top[x]];
    }
    if (d[x] < d[y])
        swap(x, y);
    add(1, 1, n, dfn[y], dfn[x], w);
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &fa[i]);
        v[fa[i]].push_back(i);
    }
    dfs(1);
    split(1, 1);
    build(1, 1, n);
    for (int i = 1; i <= q; ++i)
    {
        int op, j;
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%d%d", &a[i], &b[i]);
            change(a[i], b[i], 1);
        }
        else
        {
            scanf("%d", &j);
            change(a[j], b[j], -1);
        }
        printf("%d %d\n", mx[1], cnt[1]);
    }
}
