#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 1000000000;
struct node
{
    long long d, l, r;
} t[N * 4];
int a[N];
long long get(long long x, node b)
{
    return min(b.r, max(b.l, x + b.d));
}
void work(int p, node b)
{
    t[p].l = get(t[p].l, b);
    t[p].r = get(t[p].r, b);
    t[p].d += b.d;
}
void down(int p)
{
    work(p * 2, t[p]);
    work(p * 2 + 1, t[p]);
    t[p] = {0, 0, M};
}
void change(int p, int l, int r, int x, int y, node b)
{
    if (x <= l && r <= y)
    {
        work(p, b);
        return;
    }
    down(p);
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, y, b);
    if (y > mid)
        change(p * 2 + 1, mid + 1, r, x, y, b);
}
long long query(int p, int l, int r, int x)
{
    if (l == r)
        return get(a[l], t[p]);
    down(p);
    int mid = (l + r) / 2;
    if (x <= mid)
        return query(p * 2, l, mid, x);
    return query(p * 2 + 1, mid + 1, r, x);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= 4 * n; ++i)
        t[i].r = M;
    while (q--)
    {
        int op, x, y, v, c;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            scanf("%d%d%d", &y, &v, &c);
            change(1, 1, n, x, y, {v, 0, c});
        }
        else
            printf("%lld\n", query(1, 1, n, x));
    }
}
