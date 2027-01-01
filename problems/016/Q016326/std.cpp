#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    long long sum;
    int zero;
} t[4 * N];
int b[4 * N], d[4 * N];
node join(node x, node y)
{
    return {x.sum + y.sum, x.zero + y.zero};
}
node calc(int len, long long p)
{
    int u = len / p;
    long long v = len % p;
    return {u * p * (p - 1) / 2 + v * (v - 1) / 2, u + (v > 0)};
}
void setval(int k, int l, int r, int x, int p)
{
    b[k] = x;
    d[k] = p;
    int a = (l + x) % p;
    node u = calc(a, p), v = calc(a + r - l + 1, p);
    t[k] = {v.sum - u.sum, v.zero - u.zero};
}
void push(int k, int l, int r)
{
    if (!d[k])
        return;
    int mid = (l + r) / 2;
    setval(k * 2, l, mid, b[k], d[k]);
    setval(k * 2 + 1, mid + 1, r, b[k], d[k]);
    d[k] = 0;
}
void update(int k, int l, int r, int a, int h, int x, int p)
{
    if (a <= l && r <= h)
    {
        setval(k, l, r, x, p);
        return;
    }
    push(k, l, r);
    int mid = (l + r) / 2;
    if (a <= mid)
        update(k * 2, l, mid, a, h, x, p);
    if (h > mid)
        update(k * 2 + 1, mid + 1, r, a, h, x, p);
    t[k] = join(t[k * 2], t[k * 2 + 1]);
}
node query(int k, int l, int r, int a, int h)
{
    if (a <= l && r <= h)
        return t[k];
    push(k, l, r);
    int mid = (l + r) / 2;
    if (h <= mid)
        return query(k * 2, l, mid, a, h);
    if (a > mid)
        return query(k * 2 + 1, mid + 1, r, a, h);
    return join(query(k * 2, l, mid, a, h), query(k * 2 + 1, mid + 1, r, a, h));
}
int main()
{
    int n, q;
    cin >> n >> q;
    setval(1, 1, n, 0, 1);
    while (q--)
    {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1)
        {
            int x, p;
            cin >> x >> p;
            update(1, 1, n, l, r, ((x - l) % p + p) % p, p);
        }
        else
        {
            node z = query(1, 1, n, l, r);
            cout << z.sum << " " << z.zero << "\n";
        }
    }
}
