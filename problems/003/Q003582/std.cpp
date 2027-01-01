#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct node
{
    int l, r, v;
} t[N * 38];
int root[N], tot;
int build(int l, int r)
{
    int p = ++tot;
    if (l == r)
    {
        scanf("%d", &t[p].v);
        return p;
    }
    int mid = (l + r) / 2;
    t[p].l = build(l, mid);
    t[p].r = build(mid + 1, r);
    return p;
}
int change(int old, int l, int r, int x, int v)
{
    int p = ++tot;
    t[p] = t[old];
    if (l == r)
    {
        t[p].v = v;
        return p;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        t[p].l = change(t[old].l, l, mid, x, v);
    else
        t[p].r = change(t[old].r, mid + 1, r, x, v);
    return p;
}
int get(int p, int l, int r, int x)
{
    if (l == r)
        return t[p].v;
    int mid = (l + r) / 2;
    if (x <= mid)
        return get(t[p].l, l, mid, x);
    return get(t[p].r, mid + 1, r, x);
}
int main()
{
    int n, q;
    cin >> n >> q;
    root[0] = build(1, n);
    for (int i = 1; i <= q; ++i)
    {
        int op, v, x, y;
        scanf("%d%d%d", &op, &v, &x);
        int p = root[v];
        if (op == 1)
        {
            scanf("%d", &y);
            if (x != y)
            {
                int a = get(p, 1, n, x), b = get(p, 1, n, y);
                p = change(p, 1, n, x, b);
                p = change(p, 1, n, y, a);
            }
        }
        else
            printf("%d\n", get(p, 1, n, x));
        root[i] = p;
    }
}
