#include <bits/stdc++.h>
using namespace std;
const int N = 60000 + 10;
struct node
{
    int l, r;
    long long sum, tag;
} t[N * 69];
int root[N], tot;
int change(int old, int l, int r, int x, int y, int d)
{
    int p = ++tot;
    t[p] = t[old];
    t[p].sum += 1LL * (min(r, y) - max(l, x) + 1) * d;
    if (x <= l && r <= y)
    {
        t[p].tag += d;
        return p;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        t[p].l = change(t[old].l, l, mid, x, y, d);
    if (y > mid)
        t[p].r = change(t[old].r, mid + 1, r, x, y, d);
    return p;
}
long long query(int p, int l, int r, int x, int y, long long add)
{
    if (x <= l && r <= y)
        return t[p].sum + add * (r - l + 1);
    add += t[p].tag;
    int mid = (l + r) / 2;
    long long ans = 0;
    if (x <= mid)
        ans += query(t[p].l, l, mid, x, y, add);
    if (y > mid)
        ans += query(t[p].r, mid + 1, r, x, y, add);
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, v, u, l, r, d;
        scanf("%d%d", &op, &v);
        if (op == 1)
        {
            scanf("%d%d%d", &l, &r, &d);
            root[i] = change(root[v], 1, n, l, r, d);
        }
        else
        {
            scanf("%d%d%d", &u, &l, &r);
            root[i] = root[v];
            printf("%lld\n", query(root[v], 1, n, l, r, 0) - query(root[u], 1, n, l, r, 0));
        }
    }
}
