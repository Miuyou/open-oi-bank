#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
const long long inf = 1LL << 60;
struct tag
{
    long long d, h, v, p;
};
tag a[N];
long long mx[N], hi[N];
void build(int p, int l, int r)
{
    a[p] = {0, 0, -inf, -inf};
    if (l == r)
    {
        cin >> mx[p];
        hi[p] = mx[p];
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    hi[p] = mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
}
void put(int p, tag b)
{
    tag &x = a[p];
    hi[p] = max({hi[p], mx[p] + b.h, b.p});
    if (x.v == -inf)
    {
        x.h = max(x.h, x.d + b.h);
        x.d += b.d;
    }
    else
    {
        x.p = max(x.p, x.v + b.h);
        x.v += b.d;
    }
    mx[p] += b.d;
    if (b.v != -inf)
    {
        x.v = mx[p] = b.v;
        x.p = max(x.p, b.p);
    }
}
int L, R;
tag d;
pair<long long, long long> work(int p, int l, int r)
{
    if (L <= l && r <= R)
    {
        put(p, d);
        return {mx[p], hi[p]};
    }
    put(p * 2, a[p]);
    put(p * 2 + 1, a[p]);
    a[p] = {0, 0, -inf, -inf};
    int m = (l + r) / 2;
    pair<long long, long long> x = {-inf, -inf}, y = x;
    if (L <= m)
        x = work(p * 2, l, m);
    if (R > m)
        y = work(p * 2 + 1, m + 1, r);
    mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
    hi[p] = max(hi[p * 2], hi[p * 2 + 1]);
    return {max(x.first, y.first), max(x.second, y.second)};
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int t, x;
        cin >> t >> L >> R;
        d = {0, 0, -inf, -inf};
        if (t == 1)
        {
            cin >> x;
            d = {x, max(0, x), -inf, -inf};
        }
        if (t == 3)
        {
            cin >> x;
            d = {0, 0, x, x};
        }
        auto z = work(1, 1, n);
        if (t == 2)
            cout << z.first << ' ' << z.second << '\n';
    }
}
