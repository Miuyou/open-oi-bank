#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct node
{
    long long sum;
    int w, pos;
} t[N * 4];
node merge(node a, node b)
{
    node c = a.w >= b.w ? a : b;
    c.sum = a.sum + b.sum;
    return c;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        int x;
        scanf("%d", &x);
        t[p] = {x, x, l};
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
}
void clear(int p, int l, int r, int x)
{
    if (l == r)
    {
        t[p] = {0, 0, l};
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        clear(p * 2, l, mid, x);
    else
        clear(p * 2 + 1, mid + 1, r, x);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
        return t[p];
    int mid = (l + r) / 2;
    if (b <= mid)
        return query(p * 2, l, mid, a, b);
    if (a > mid)
        return query(p * 2 + 1, mid + 1, r, a, b);
    return merge(query(p * 2, l, mid, a, b), query(p * 2 + 1, mid + 1, r, a, b));
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    long long z = 0;
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int l = (x + z) % n + 1, r = (y + z) % n + 1;
        if (l > r)
            swap(l, r);
        node u = query(1, 1, n, l, r);
        z = u.sum - u.w;
        if (u.w)
            clear(1, 1, n, u.pos);
        printf("%lld\n", z);
    }
}
