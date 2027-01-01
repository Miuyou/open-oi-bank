#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200000 + 10;
int a[N], mx[4 * N];
ll sum[4 * N];
void up(int p)
{
    sum[p] = sum[p * 2] + sum[p * 2 + 1];
    mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        mx[p] = a[l];
        sum[p] = a[l];
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    up(p);
}
void update(int p, int l, int r, int x, int v)
{
    if (l == r)
    {
        mx[p] = v;
        sum[p] = v;
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        update(p * 2, l, m, x, v);
    else
        update(p * 2 + 1, m + 1, r, x, v);
    up(p);
}
int first(int p, int l, int r, int x, ll b, ll &s, int &v)
{
    if (l >= x)
    {
        int w = max(v, mx[p]);
        if (s + sum[p] - w <= b)
        {
            s += sum[p];
            v = w;
            return 0;
        }
        if (l == r)
            return l;
    }
    int m = (l + r) / 2;
    if (x <= m)
    {
        int z = first(p * 2, l, m, x, b, s, v);
        if (z)
            return z;
    }
    return first(p * 2 + 1, m + 1, r, x, b, s, v);
}
int main()
{
    int n, q, last = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    build(1, 1, n);
    while (q--)
    {
        int op, x;
        ll b;
        scanf("%d%d%lld", &op, &x, &b);
        x = (x + last) % n + 1;
        if (op == 1)
            update(1, 1, n, x, b);
        else
        {
            ll s = 0;
            int v = 0, pos = first(1, 1, n, x, b, s, v);
            last = pos ? pos - 1 : n;
            printf("%d\n", last);
        }
    }
}
