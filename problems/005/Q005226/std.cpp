#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
long long mx[N];
void build(int p, int l, int r)
{
    if (l == r)
    {
        cin >> mx[p];
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
}
void add(int p, int l, int r, int x, int d)
{
    if (l == r)
    {
        mx[p] += d;
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        add(p * 2, l, m, x, d);
    else
        add(p * 2 + 1, m + 1, r, x, d);
    mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
}
long long work(int p, int l, int r, int x, int y, int k)
{
    if (mx[p] < k)
        return 0;
    if (l == r)
    {
        long long d = mx[p] / k;
        mx[p] %= k;
        return d;
    }
    int m = (l + r) / 2;
    long long z = 0;
    if (x <= m)
        z += work(p * 2, l, m, x, y, k);
    if (y > m)
        z += work(p * 2 + 1, m + 1, r, x, y, k);
    mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
    return z;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int t, x, y, k;
        cin >> t >> x >> y;
        if (t == 1)
            add(1, 1, n, x, y);
        else
        {
            cin >> k;
            cout << work(1, 1, n, x, y, k) << '\n';
        }
    }
}
