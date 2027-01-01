#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int ls[N * 19], rs[N * 19], cnt[N * 19], fa[N], root[N], ans[N], tot;
int build(int l, int r, int x)
{
    int p = ++tot;
    cnt[p] = 1;
    if (l == r)
        return p;
    int mid = (l + r) / 2;
    if (x <= mid)
        ls[p] = build(l, mid, x);
    else
        rs[p] = build(mid + 1, r, x);
    return p;
}
int merge(int x, int y, int l, int r)
{
    if (!x || !y)
        return x + y;
    if (l == r)
        return x;
    int mid = (l + r) / 2;
    ls[x] = merge(ls[x], ls[y], l, mid);
    rs[x] = merge(rs[x], rs[y], mid + 1, r);
    cnt[x] = cnt[ls[x]] + cnt[rs[x]];
    return x;
}
int query(int p, int l, int r)
{
    if (!p || l == r)
        return l;
    int mid = (l + r) / 2;
    if (cnt[ls[p]] < mid - l + 1)
        return query(ls[p], l, mid);
    return query(rs[p], mid + 1, r);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d%d", &fa[i], &x);
        root[i] = build(1, n + 1, x);
    }
    for (int i = n; i >= 1; --i)
    {
        ans[i] = query(root[i], 1, n + 1);
        int f = fa[i];
        if (f)
            root[f] = merge(root[f], root[i], 1, n + 1);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
