#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ls[N * 31], rs[N * 31], val[N * 31], root[N], tot;
int change(int old, int l, int r, int x, int v)
{
    int p = ++tot;
    ls[p] = ls[old];
    rs[p] = rs[old];
    if (l == r)
    {
        val[p] = v;
        return p;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        ls[p] = change(ls[old], l, mid, x, v);
    else
        rs[p] = change(rs[old], mid + 1, r, x, v);
    return p;
}
void query(int x, int y, int l, int r)
{
    if (x == y)
    {
        puts("0 0 0");
        return;
    }
    if (l == r)
    {
        printf("%d %d %d\n", l, val[x], val[y]);
        return;
    }
    int mid = (l + r) / 2;
    if (ls[x] != ls[y])
        query(ls[x], ls[y], l, mid);
    else
        query(rs[x], rs[y], mid + 1, r);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, v, x;
        scanf("%d%d%d", &op, &v, &x);
        if (op == 1)
            root[i] = change(root[v], 1, n, x, i);
        else
        {
            query(root[v], root[x], 1, n);
            root[i] = root[v];
        }
    }
}
