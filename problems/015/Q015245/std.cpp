#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int mx[N * 4];
long long sum[N * 4];
void pull(int p)
{
    mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
    sum[p] = sum[p * 2] + sum[p * 2 + 1];
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        cin >> mx[p];
        sum[p] = mx[p];
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    pull(p);
}
void change(int p, int l, int r, int x, int y, int b)
{
    if (mx[p] < b)
        return;
    if (l == r)
    {
        int v = mx[p];
        mx[p] = abs(v / b - v % b);
        sum[p] = mx[p];
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        change(p * 2, l, m, x, y, b);
    if (y > m)
        change(p * 2 + 1, m + 1, r, x, y, b);
    pull(p);
}
long long query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return sum[p];
    int m = (l + r) / 2;
    long long ans = 0;
    if (x <= m)
        ans += query(p * 2, l, m, x, y);
    if (y > m)
        ans += query(p * 2 + 1, m + 1, r, x, y);
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1)
        {
            int b;
            cin >> b;
            change(1, 1, n, l, r, b);
        }
        else
            cout << query(1, 1, n, l, r) << "\n";
    }
}
