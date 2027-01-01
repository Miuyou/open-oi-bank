#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long a[N], sum[N * 4], mx[N * 4];
int n;
void calc(int p, int i)
{
    sum[p] = i == 1 ? 0 : abs(a[i] - a[i - 1]);
    mx[p] = 0;
    if (i > 1 && i < n)
        mx[p] = sum[p] + abs(a[i + 1] - a[i]) - abs(a[i + 1] - a[i - 1]);
}
void up(int p)
{
    sum[p] = sum[p * 2] + sum[p * 2 + 1];
    mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        calc(p, l);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    up(p);
}
void change(int p, int l, int r, int x)
{
    if (l == r)
    {
        calc(p, l);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x);
    else
        change(p * 2 + 1, mid + 1, r, x);
    up(p);
}
long long query(int p, int l, int r, int u, int v, bool best)
{
    if (u <= l && r <= v)
        return best ? mx[p] : sum[p];
    int mid = (l + r) / 2;
    long long x = 0, y = 0;
    if (u <= mid)
        x = query(p * 2, l, mid, u, v, best);
    if (v > mid)
        y = query(p * 2 + 1, mid + 1, r, u, v, best);
    return best ? max(x, y) : x + y;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    build(1, 1, n);
    long long z = 0;
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        int l = (x + z) % n + 1;
        if (op == 1)
        {
            a[l] = y;
            for (int i = max(1, l - 1); i <= min(l + 1, n); ++i)
                change(1, 1, n, i);
        }
        else
        {
            int r = (y + z) % n + 1;
            if (l > r)
                swap(l, r);
            z = l < r ? query(1, 1, n, l + 1, r, 0) : 0;
            if (l + 1 < r)
                z -= query(1, 1, n, l + 1, r - 1, 1);
            printf("%lld\n", z);
        }
    }
}
