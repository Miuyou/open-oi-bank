#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct val
{
    long long w, c;
};
struct node
{
    long long l, r;
    val x, y, z;
} t[4 * N];
long long tag[4 * N], a[N], b[N], w[N], s[N];
val best(val x, val y)
{
    if (x.w != y.w)
        return x.w < y.w ? x : y;
    return {x.w, x.c + y.c};
}
node join(node x, node y)
{
    val z = {x.x.w + y.y.w, x.x.c * y.y.c};
    return {x.l, y.r, best(x.x, y.x), best(x.y, y.y), best(best(x.z, y.z), z)};
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p] = {s[l], s[l], {s[l] + a[l], 1}, {b[l] - s[l], 1}, {LLONG_MAX, 0}};
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
void shift(int p, long long v)
{
    t[p].l += v;
    t[p].r += v;
    t[p].x.w += v;
    t[p].y.w -= v;
    tag[p] += v;
}
void push(int p)
{
    if (!tag[p])
        return;
    shift(p * 2, tag[p]);
    shift(p * 2 + 1, tag[p]);
    tag[p] = 0;
}
void update(int p, int l, int r, int pos, long long v)
{
    if (pos <= l)
    {
        shift(p, v);
        return;
    }
    push(p);
    int mid = (l + r) / 2;
    if (pos <= mid)
        update(p * 2, l, mid, pos, v);
    update(p * 2 + 1, mid + 1, r, pos, v);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return t[p];
    push(p);
    int mid = (l + r) / 2;
    if (y <= mid)
        return query(p * 2, l, mid, x, y);
    if (x > mid)
        return query(p * 2 + 1, mid + 1, r, x, y);
    return join(query(p * 2, l, mid, x, y), query(p * 2 + 1, mid + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i < n; ++i)
    {
        cin >> w[i];
        s[i + 1] = s[i] + w[i];
    }
    build(1, 1, n);
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int i, v;
            cin >> i >> v;
            update(1, 1, n, i + 1, v - w[i]);
            w[i] = v;
        }
        else
        {
            int l, r;
            cin >> l >> r;
            node u = query(1, 1, n, l, r);
            cout << u.r - u.l + u.z.w << " " << u.z.c << "\n";
        }
    }
}
