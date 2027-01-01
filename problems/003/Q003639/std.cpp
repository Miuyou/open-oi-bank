#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int id[N];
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
    id[tim] = x;
    if (son[x])
        split(son[x], h);
    for (int y : v[x])
    {
        if (y != son[x])
            split(y, y);
    }
}
char a[N];
int sum[N * 4];
bool tag[N * 4];
void build(int p, int l, int r)
{
    if (l == r)
    {
        sum[p] = a[id[l]] - '0';
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    sum[p] = sum[p * 2] + sum[p * 2 + 1];
}
void flip(int p, int len)
{
    sum[p] = len - sum[p];
    tag[p] = !tag[p];
}
void down(int p, int l, int r)
{
    if (!tag[p])
        return;
    int mid = (l + r) / 2;
    flip(p * 2, mid - l + 1);
    flip(p * 2 + 1, r - mid);
    tag[p] = false;
}
void change(int p, int l, int r, int L, int R)
{
    if (L <= l && r <= R)
    {
        flip(p, r - l + 1);
        return;
    }
    down(p, l, r);
    int mid = (l + r) / 2;
    if (L <= mid)
        change(p * 2, l, mid, L, R);
    if (R > mid)
        change(p * 2 + 1, mid + 1, r, L, R);
    sum[p] = sum[p * 2] + sum[p * 2 + 1];
}
int query(int p, int l, int r, int L, int R)
{
    if (L <= l && r <= R)
        return sum[p];
    down(p, l, r);
    int mid = (l + r) / 2, ans = 0;
    if (L <= mid)
        ans += query(p * 2, l, mid, L, R);
    if (R > mid)
        ans += query(p * 2 + 1, mid + 1, r, L, R);
    return ans;
}
int solve(int x, int y)
{
    int ans = 0;
    while (top[x] != top[y])
    {
        if (d[top[x]] < d[top[y]])
            swap(x, y);
        ans += query(1, 1, n, dfn[top[x]], dfn[x]);
        x = fa[top[x]];
    }
    if (d[x] < d[y])
        swap(x, y);
    return ans + query(1, 1, n, dfn[y], dfn[x]);
}
int main()
{
    int q;
    cin >> n >> q;
    scanf("%s", a + 1);
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &fa[i]);
        v[fa[i]].push_back(i);
    }
    dfs(1);
    split(1, 1);
    build(1, 1, n);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 1)
            change(1, 1, n, dfn[x], dfn[x] + sz[x] - 1);
        else
        {
            scanf("%d", &y);
            printf("%d\n", solve(x, y));
        }
    }
}
