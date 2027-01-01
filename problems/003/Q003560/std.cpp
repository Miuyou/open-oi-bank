#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct node
{
    long long d;
    int pos;
} t[N * 4];
long long add[N * 4], low[N * 4];
node best(node x, node y)
{
    return x.d >= y.d ? x : y;
}
void build(int p, int l, int r)
{
    t[p].pos = l;
    if (l == r)
        return;
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
}
void apply(int p, int l, long long a, long long b)
{
    t[p].d += a;
    if (t[p].d <= b)
        t[p] = {b, l};
    add[p] += a;
    low[p] = max(low[p] + a, b);
}
void push(int p, int l, int mid)
{
    apply(p * 2, l, add[p], low[p]);
    apply(p * 2 + 1, mid + 1, add[p], low[p]);
    add[p] = low[p] = 0;
}
void change(int p, int l, int r, int x, int y, int v)
{
    if (x <= l && r <= y)
    {
        apply(p, l, -v, 0);
        return;
    }
    int mid = (l + r) / 2;
    push(p, l, mid);
    if (x <= mid)
        change(p * 2, l, mid, x, y, v);
    if (y > mid)
        change(p * 2 + 1, mid + 1, r, x, y, v);
    t[p] = best(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return t[p];
    int mid = (l + r) / 2;
    push(p, l, mid);
    if (y <= mid)
        return query(p * 2, l, mid, x, y);
    if (x > mid)
        return query(p * 2 + 1, mid + 1, r, x, y);
    return best(query(p * 2, l, mid, x, y), query(p * 2 + 1, mid + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, l, r;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1)
        {
            int v;
            scanf("%d", &v);
            change(1, 1, n, l, r, v);
        }
        else
        {
            node u = query(1, 1, n, l, r);
            printf("%lld %d\n", u.d, u.pos);
        }
    }
}
