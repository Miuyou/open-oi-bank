#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ls[N * 19], rs[N * 19], cnt[N * 19], root[N], tot;
int insert(int old, int l, int r, int x)
{
    int p = ++tot;
    cnt[p] = cnt[old] + 1;
    ls[p] = ls[old];
    rs[p] = rs[old];
    if (l == r)
        return p;
    int mid = (l + r) / 2;
    if (x <= mid)
        ls[p] = insert(ls[old], l, mid, x);
    else
        rs[p] = insert(rs[old], mid + 1, r, x);
    return p;
}
int solve(int p, int q, int l, int r, int c)
{
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    int d = cnt[rs[q]] - cnt[rs[p]];
    if (c + d >= mid + 1)
        return solve(rs[p], rs[q], mid + 1, r, c);
    return solve(ls[p], ls[q], l, mid, c + d);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        root[i] = insert(root[i - 1], 0, n, min(x, n));
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%d\n", solve(root[l - 1], root[r], 0, n, 0));
    }
}
