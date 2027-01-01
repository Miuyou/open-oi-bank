#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
const int M = (1 << 20) - 1;
int c[N * 4][20], a[N * 4], b[N * 4];
void up(int p)
{
    for (int i = 0; i < 20; ++i)
        c[p][i] = c[p * 2][i] + c[p * 2 + 1][i];
}
void build(int p, int l, int r)
{
    a[p] = M;
    if (l == r)
    {
        int v;
        scanf("%d", &v);
        for (int i = 0; i < 20; ++i)
            c[p][i] = v >> i & 1;
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    up(p);
}
void work(int p, int len, int x, int y)
{
    for (int i = 0; i < 20; ++i)
    {
        if (y >> i & 1)
            c[p][i] = len;
        else if (!(x >> i & 1))
            c[p][i] = 0;
    }
    a[p] &= x;
    b[p] = (b[p] & x) | y;
}
void down(int p, int l, int r)
{
    if (a[p] == M && !b[p])
        return;
    int mid = (l + r) / 2;
    work(p * 2, mid - l + 1, a[p], b[p]);
    work(p * 2 + 1, r - mid, a[p], b[p]);
    a[p] = M;
    b[p] = 0;
}
void change(int p, int l, int r, int x, int y, int u, int v)
{
    if (x <= l && r <= y)
    {
        work(p, r - l + 1, u, v);
        return;
    }
    down(p, l, r);
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, y, u, v);
    if (y > mid)
        change(p * 2 + 1, mid + 1, r, x, y, u, v);
    up(p);
}
long long query(int p, int l, int r, int x, int y)
{
    long long s = 0;
    if (x <= l && r <= y)
    {
        for (int i = 0; i < 20; ++i)
            s += 1LL * c[p][i] << i;
        return s;
    }
    down(p, l, r);
    int mid = (l + r) / 2;
    if (x <= mid)
        s += query(p * 2, l, mid, x, y);
    if (y > mid)
        s += query(p * 2 + 1, mid + 1, r, x, y);
    return s;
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
            printf("%lld\n", query(1, 1, n, l, r));
        else
        {
            scanf("%d", &v);
            if (op == 1)
                change(1, 1, n, l, r, v, 0);
            else
                change(1, 1, n, l, r, M, v);
        }
    }
}
