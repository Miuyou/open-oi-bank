#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 998244353;
struct mat
{
    long long a, b, c, d;
    mat operator+(const mat &x) const
    {
        return {(a + x.a) % mod, (b + x.b) % mod, (c + x.c) % mod, (d + x.d) % mod};
    }
    mat operator*(const mat &x) const
    {
        return {(a * x.a + b * x.c) % mod, (a * x.b + b * x.d) % mod,
                (c * x.a + d * x.c) % mod, (c * x.b + d * x.d) % mod};
    }
} t[4 * N], tag[4 * N];
const mat id = {1, 0, 0, 1};
bool mark[4 * N];
void apply(int p, mat m)
{
    mat v = {m.a, m.c, m.b, m.d};
    t[p] = m * t[p] * v;
    tag[p] = m * tag[p];
    mark[p] = true;
}
void push(int p)
{
    if (!mark[p])
        return;
    apply(p * 2, tag[p]);
    apply(p * 2 + 1, tag[p]);
    tag[p] = id;
    mark[p] = false;
}
long long x[N], y[N];
void build(int p, int l, int r)
{
    tag[p] = id;
    if (l == r)
    {
        long long u = x[l], v = y[l];
        t[p] = {u * u % mod, u * v % mod, u * v % mod, v * v % mod};
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = t[p * 2] + t[p * 2 + 1];
}
void update(int p, int l, int r, int a, int b, mat m)
{
    if (a <= l && r <= b)
    {
        apply(p, m);
        return;
    }
    push(p);
    int mid = (l + r) / 2;
    if (a <= mid)
        update(p * 2, l, mid, a, b, m);
    if (b > mid)
        update(p * 2 + 1, mid + 1, r, a, b, m);
    t[p] = t[p * 2] + t[p * 2 + 1];
}
mat query(int p, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
        return t[p];
    push(p);
    int mid = (l + r) / 2;
    if (b <= mid)
        return query(p * 2, l, mid, a, b);
    if (a > mid)
        return query(p * 2 + 1, mid + 1, r, a, b);
    return query(p * 2, l, mid, a, b) + query(p * 2 + 1, mid + 1, r, a, b);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int i = 1; i <= n; ++i)
        cin >> y[i];
    build(1, 1, n);
    while (q--)
    {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 3)
        {
            mat s = query(1, 1, n, l, r);
            cout << (s.a + s.d - 2 * s.b + 2LL * mod) % mod << "\n";
        }
        else
        {
            int c;
            cin >> c;
            mat m = id;
            if (op == 1)
                m.b = c;
            else
                m.c = c;
            update(1, 1, n, l, r, m);
        }
    }
}
