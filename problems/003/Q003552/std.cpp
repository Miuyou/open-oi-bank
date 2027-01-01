#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int ls[N * 19], rs[N * 19], low[N * 19], high[N * 19], root[N], tot;
long long ans;
void up(int p)
{
    low[p] = low[ls[p]];
    high[p] = high[rs[p]];
}
int build(int l, int r, int x)
{
    int p = ++tot;
    if (l == r)
    {
        low[p] = high[p] = 1;
        return p;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        ls[p] = build(l, mid, x);
    else
        rs[p] = build(mid + 1, r, x);
    up(p);
    return p;
}
int merge(int x, int y, int l, int r)
{
    if (!x || !y)
        return x + y;
    if (l == r)
    {
        low[x] += low[y];
        high[x] = low[x];
        return x;
    }
    ans += 1LL * high[ls[x]] * low[rs[y]] + 1LL * high[ls[y]] * low[rs[x]];
    int mid = (l + r) / 2;
    ls[x] = merge(ls[x], ls[y], l, mid);
    rs[x] = merge(rs[x], rs[y], mid + 1, r);
    up(x);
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
        ans = 0;
        root[x] = merge(root[x], root[y], 1, n);
        root[y] = 0;
        printf("%lld\n", ans);
    }
}
