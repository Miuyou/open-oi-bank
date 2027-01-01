#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
struct node
{
    int v, cnt;
} t[N * 4];
node merge(node a, node b)
{
    if (a.v < b.v)
        return a;
    if (a.v > b.v)
        return b;
    return {a.v, a.cnt + b.cnt};
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        scanf("%d", &t[p].v);
        t[p].cnt = 1;
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
}
void change(int p, int l, int r, int x, int v)
{
    if (l == r)
    {
        t[p].v = v;
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, v);
    else
        change(p * 2 + 1, mid + 1, r, x, v);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return t[p];
    int mid = (l + r) / 2;
    if (y <= mid)
        return query(p * 2, l, mid, x, y);
    if (x > mid)
        return query(p * 2 + 1, mid + 1, r, x, y);
    return merge(query(p * 2, l, mid, x, y), query(p * 2 + 1, mid + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
            change(1, 1, n, x, y);
        else
        {
            node a = query(1, 1, n, x, y);
            printf("%d %d\n", a.v, a.cnt);
        }
    }
}
