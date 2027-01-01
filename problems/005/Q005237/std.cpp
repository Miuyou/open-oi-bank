#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N], mx[N * 4], tag[N * 4];
void build(int p, int l, int r)
{
    mx[p] = a[r];
    if (l == r)
        return;
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
}
int find(int p, int l, int r, int x)
{
    if (mx[p] < x)
        return r + 1;
    if (l == r)
        return l;
    int m = (l + r) / 2;
    x -= tag[p];
    if (mx[p * 2] >= x)
        return find(p * 2, l, m, x);
    return find(p * 2 + 1, m + 1, r, x);
}
void add(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
    {
        ++mx[p];
        ++tag[p];
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        add(p * 2, l, m, x, y);
    if (y > m)
        add(p * 2 + 1, m + 1, r, x, y);
    mx[p] = mx[p * 2 + 1] + tag[p];
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    build(1, 1, n);
    while (q--)
    {
        int t, l, r;
        cin >> t >> l >> r;
        int x = find(1, 1, n, l), y = find(1, 1, n, r + 1);
        if (t == 1)
        {
            if (x < y)
                add(1, 1, n, x, y - 1);
        }
        else
            cout << y - x << '\n';
    }
}
