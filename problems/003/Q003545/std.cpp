#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int ls[N * 19], rs[N * 19], mn[N * 19], root[N], tot, cnt;
int build(int l, int r, int x)
{
    int p = ++tot;
    mn[p] = x;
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
    {
        cnt++;
        return 0;
    }
    int mid = (l + r) / 2;
    ls[x] = merge(ls[x], ls[y], l, mid);
    rs[x] = merge(rs[x], rs[y], mid + 1, r);
    if (!ls[x] && !rs[x])
        return 0;
    mn[x] = ls[x] ? mn[ls[x]] : mn[rs[x]];
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        root[i] = build(1, n, x);
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        cnt = 0;
        root[x] = merge(root[x], root[y], 1, n);
        root[y] = 0;
        printf("%d %d\n", cnt, mn[root[x]]);
    }
}
