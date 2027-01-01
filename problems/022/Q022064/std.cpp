#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], sum[N * 4], val[N * 4];
void pull(int p)
{
    sum[p] = sum[p * 2] ^ sum[p * 2 + 1];
    val[p] = val[p * 2] | val[p * 2 + 1];
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        sum[p] = val[p] = a[l];
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    pull(p);
}
void change(int p, int l, int r, int x, int v)
{
    if (l == r)
    {
        sum[p] = val[p] = a[x] = v;
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        change(p * 2, l, m, x, v);
    else
        change(p * 2 + 1, m + 1, r, x, v);
    pull(p);
}
int query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return sum[p];
    int m = (l + r) / 2, s = 0;
    if (x <= m)
        s ^= query(p * 2, l, m, x, y);
    if (y > m)
        s ^= query(p * 2 + 1, m + 1, r, x, y);
    return s;
}
int first(int p, int l, int r, int x, int y, int b)
{
    if (x > r || y < l || !(val[p] & b))
        return 0;
    if (l == r)
        return l;
    int m = (l + r) / 2;
    int i = first(p * 2, l, m, x, y, b);
    if (i)
        return i;
    return first(p * 2 + 1, m + 1, r, x, y, b);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    build(1, 1, n);
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1)
        {
            change(1, 1, n, x, y);
            continue;
        }
        int s = query(1, 1, n, x, y);
        if (!s)
        {
            cout << "0 0\n";
            continue;
        }
        int b = 1;
        while (b <= s / 2)
            b *= 2;
        int i = first(1, 1, n, x, y, b);
        cout << i << " " << a[i] - (a[i] ^ s) << "\n";
    }
}
