#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long mn[N * 4], mx[N * 4], b[N * 4];
int a[N * 4];
void up(int p)
{
    mn[p] = min(mn[p * 2], mn[p * 2 + 1]);
    mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
}
void build(int p, int l, int r)
{
    a[p] = 1;
    if (l == r)
    {
        scanf("%lld", &mn[p]);
        mx[p] = mn[p];
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    up(p);
}
void work(int p, int x, long long y)
{
    if (x < 0)
        swap(mn[p], mx[p]);
    mn[p] = x * mn[p] + y;
    mx[p] = x * mx[p] + y;
    a[p] *= x;
    b[p] = x * b[p] + y;
}
void down(int p)
{
    if (a[p] == 1 && !b[p])
        return;
    work(p * 2, a[p], b[p]);
    work(p * 2 + 1, a[p], b[p]);
    a[p] = 1;
    b[p] = 0;
}
void change(int p, int l, int r, int x, int y, int s, long long t)
{
    if (x <= l && r <= y)
    {
        work(p, s, t);
        return;
    }
    down(p);
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, y, s, t);
    if (y > mid)
        change(p * 2 + 1, mid + 1, r, x, y, s, t);
    up(p);
}
long long lo, hi;
void query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
    {
        lo = min(lo, mn[p]);
        hi = max(hi, mx[p]);
        return;
    }
    down(p);
    int mid = (l + r) / 2;
    if (x <= mid)
        query(p * 2, l, mid, x, y);
    if (y > mid)
        query(p * 2 + 1, mid + 1, r, x, y);
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, l, r, v;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 3)
        {
            lo = LLONG_MAX;
            hi = LLONG_MIN;
            query(1, 1, n, l, r);
            printf("%lld %lld\n", lo, hi);
        }
        else
        {
            scanf("%d", &v);
            if (op == 1)
                change(1, 1, n, l, r, 1, v);
            else
                change(1, 1, n, l, r, -1, 2LL * v);
        }
    }
}
