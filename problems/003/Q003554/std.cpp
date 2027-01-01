#include <bits/stdc++.h>
using namespace std;
const int N = 80000 + 10;
struct node
{
    int ls, rs, L, R, d, cnt;
} t[N * 38];
int root[N], tot;
void up(int p)
{
    node &u = t[p], &a = t[u.ls], &b = t[u.rs];
    u.L = u.ls ? a.L : b.L;
    u.R = u.rs ? b.R : a.R;
    int gap = u.ls && u.rs ? b.L - a.R : 0;
    u.d = max({a.d, b.d, gap});
    u.cnt = (u.d == a.d ? a.cnt : 0) + (u.d == b.d ? b.cnt : 0) + (gap && u.d == gap);
}
int build(int l, int r)
{
    int p = ++tot;
    if (l == r)
    {
        t[p].L = t[p].R = l;
        return p;
    }
    int mid = (l + r) / 2;
    t[p].ls = build(l, mid);
    t[p].rs = build(mid + 1, r);
    up(p);
    return p;
}
int split(int &x, int l, int r, int a, int b)
{
    if (!x || l > b || r < a)
        return 0;
    if (a <= l && r <= b)
    {
        int y = x;
        x = 0;
        return y;
    }
    int y = ++tot, mid = (l + r) / 2;
    t[y].ls = split(t[x].ls, l, mid, a, b);
    t[y].rs = split(t[x].rs, mid + 1, r, a, b);
    if (!t[x].ls && !t[x].rs)
        x = 0;
    else
        up(x);
    if (!t[y].ls && !t[y].rs)
        return 0;
    up(y);
    return y;
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    t[x].ls = merge(t[x].ls, t[y].ls);
    t[x].rs = merge(t[x].rs, t[y].rs);
    up(x);
    return x;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    root[1] = build(1, n);
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            int y, l, r;
            scanf("%d%d%d", &y, &l, &r);
            int v = split(root[x], 1, n, l, r);
            root[y] = merge(root[y], v);
        }
        else
            printf("%d %d\n", t[root[x]].d, t[root[x]].cnt);
    }
}
