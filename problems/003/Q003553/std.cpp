#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int ls[N * 36], rs[N * 36], kind[N * 36], sum[N * 36], root[N * 2], tot;
void up(int p)
{
    kind[p] = kind[ls[p]] + kind[rs[p]];
    sum[p] = sum[ls[p]] + sum[rs[p]];
}
int build(int l, int r, int x)
{
    int p = ++tot;
    kind[p] = sum[p] = 1;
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
        sum[x] += sum[y];
        return x;
    }
    int mid = (l + r) / 2;
    ls[x] = merge(ls[x], ls[y], l, mid);
    rs[x] = merge(rs[x], rs[y], mid + 1, r);
    up(x);
    return x;
}
int split(int &x, int k)
{
    if (!k || !x)
        return 0;
    int y = x;
    if (kind[x] <= k)
    {
        x = 0;
        return y;
    }
    y = ++tot;
    int s = kind[ls[x]];
    ls[y] = split(ls[x], min(s, k));
    if (k > s)
        rs[y] = split(rs[x], k - s);
    up(x);
    up(y);
    return y;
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
    int m = n;
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            root[++m] = split(root[x], y);
            printf("%d\n", sum[root[m]]);
        }
        else
        {
            int s = kind[root[x]] + kind[root[y]];
            root[x] = merge(root[x], root[y], 1, n);
            root[y] = 0;
            printf("%d\n", s - kind[root[x]]);
        }
    }
}
