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
struct segment
{
    int l, r;
};
int a[N], w[N], mn[N * 4], tag[N * 4];
void build(int p, int l, int r)
{
    if (l == r)
    {
        mn[p] = w[l];
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    mn[p] = min(mn[p * 2], mn[p * 2 + 1]);
}
void apply_dec(int p, int k)
{
    tag[p] += k;
    mn[p] -= k;
}
void push(int p)
{
    if (!tag[p])
        return;
    apply_dec(p * 2, tag[p]);
    apply_dec(p * 2 + 1, tag[p]);
    tag[p] = 0;
}
void change(int p, int l, int r, int L, int R, int k)
{
    if (L <= l && r <= R)
    {
        apply_dec(p, k);
        return;
    }
    push(p);
    int mid = (l + r) / 2;
    if (L <= mid)
        change(p * 2, l, mid, L, R, k);
    if (R > mid)
        change(p * 2 + 1, mid + 1, r, L, R, k);
    mn[p] = min(mn[p * 2], mn[p * 2 + 1]);
}
int query(int p, int l, int r, int L, int R)
{
    if (L <= l && r <= R)
        return mn[p];
    push(p);
    int mid = (l + r) / 2, res = 1000000000;
    if (L <= mid)
        res = min(res, query(p * 2, l, mid, L, R));
    if (R > mid)
        res = min(res, query(p * 2 + 1, mid + 1, r, L, R));
    return res;
}
bool take(int x, int y, int k)
{
    vector<segment> seg;
    while (top[x] != top[y])
    {
        if (d[top[x]] < d[top[y]])
            swap(x, y);
        seg.push_back({dfn[top[x]], dfn[x]});
        x = fa[top[x]];
    }
    if (d[x] > d[y])
        swap(x, y);
    if (x != y)
        seg.push_back({dfn[x] + 1, dfn[y]});
    for (auto e : seg)
    {
        if (query(1, 1, n, e.l, e.r) < k)
            return false;
    }
    for (auto e : seg)
        change(1, 1, n, e.l, e.r, k);
    return true;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d%d", &fa[i], &a[i]);
        v[fa[i]].push_back(i);
    }
    dfs(1);
    split(1, 1);
    for (int i = 2; i <= n; ++i)
        w[dfn[i]] = a[i];
    build(1, 1, n);
    while (q--)
    {
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        printf("%d\n", take(x, y, k));
    }
}
