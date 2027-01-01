#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N], c[N * 2], t[N * 8];
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p] = !c[l];
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = t[p * 2] + t[p * 2 + 1];
}
void change(int p, int l, int r, int x, int v)
{
    if (l == r)
    {
        c[x] += v;
        t[p] = !c[x];
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, v);
    else
        change(p * 2 + 1, mid + 1, r, x, v);
    t[p] = t[p * 2] + t[p * 2 + 1];
}
int get(int p, int l, int r, int k)
{
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    if (k <= t[p * 2])
        return get(p * 2, l, mid, k);
    return get(p * 2 + 1, mid + 1, r, k - t[p * 2]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    int m = n * 2;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        if (a[i] <= m)
            c[a[i]]++;
    }
    build(1, 1, m);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            scanf("%d", &y);
            if (a[x] <= m)
                change(1, 1, m, a[x], -1);
            a[x] = y;
            if (y <= m)
                change(1, 1, m, y, 1);
        }
        else
            printf("%d\n", get(1, 1, m, x));
    }
}
