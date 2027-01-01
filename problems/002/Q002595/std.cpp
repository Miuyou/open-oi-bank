#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct node
{
    int l, r, cnt;
} t[N * 4];
int tag[N * 4];
node merge(node a, node b)
{
    return {a.l, b.r, a.cnt + b.cnt - (a.r == b.l)};
}
void setval(int p, int v)
{
    t[p] = {v, v, 1};
    tag[p] = v;
}
void down(int p)
{
    if (tag[p] < 0)
        return;
    setval(p * 2, tag[p]);
    setval(p * 2 + 1, tag[p]);
    tag[p] = -1;
}
void build(int p, int l, int r)
{
    tag[p] = -1;
    if (l == r)
    {
        int v;
        scanf("%d", &v);
        setval(p, v);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
}
void change(int p, int l, int r, int x, int y, int v)
{
    if (x <= l && r <= y)
    {
        setval(p, v);
        return;
    }
    down(p);
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, y, v);
    if (y > mid)
        change(p * 2 + 1, mid + 1, r, x, y, v);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return t[p];
    down(p);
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
        int op, l, r, v;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1)
        {
            scanf("%d", &v);
            change(1, 1, n, l, r, v);
        }
        else
            printf("%d\n", query(1, 1, n, l, r).cnt);
    }
}
