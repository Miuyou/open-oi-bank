#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct node
{
    int ls, rs, pre, suf, len, pos;
} t[N * 19];
int root[N], f[N], sz[N], tot;
int find(int x)
{
    if (x == f[x])
        return x;
    return f[x] = find(f[x]);
}
void up(int x, int l, int r)
{
    int mid = (l + r) / 2;
    node &p = t[x], a = t[p.ls], b = t[p.rs];
    p.pre = a.pre;
    p.suf = b.suf;
    if (a.pre == mid - l + 1)
        p.pre += b.pre;
    if (b.suf == r - mid)
        p.suf += a.suf;
    p.len = a.len;
    p.pos = a.pos;
    if (a.suf + b.pre > p.len)
    {
        p.len = a.suf + b.pre;
        p.pos = mid - a.suf + 1;
    }
    if (b.len > p.len)
    {
        p.len = b.len;
        p.pos = b.pos;
    }
}
int build(int l, int r, int p)
{
    int x = ++tot;
    if (l == r)
    {
        t[x] = {0, 0, 1, 1, 1, l};
        return x;
    }
    int mid = (l + r) / 2;
    if (p <= mid)
        t[x].ls = build(l, mid, p);
    else
        t[x].rs = build(mid + 1, r, p);
    up(x, l, r);
    return x;
}
int merge(int x, int y, int l, int r)
{
    if (!x || !y)
        return x + y;
    int mid = (l + r) / 2;
    t[x].ls = merge(t[x].ls, t[y].ls, l, mid);
    t[x].rs = merge(t[x].rs, t[y].rs, mid + 1, r);
    up(x, l, r);
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        sz[i] = 1;
        root[i] = build(1, n, i);
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        x = find(x);
        y = find(y);
        if (x != y)
        {
            if (sz[x] < sz[y])
                swap(x, y);
            f[y] = x;
            sz[x] += sz[y];
            root[x] = merge(root[x], root[y], 1, n);
        }
        node u = t[root[x]];
        printf("%d %d\n", u.len, u.pos);
    }
}
