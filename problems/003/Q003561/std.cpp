#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct tag
{
    long long sum, high;
    bool reset;
} t[N * 4];
long long mx[N * 4], hist[N * 4];
void up(int p)
{
    mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
    hist[p] = max(hist[p * 2], hist[p * 2 + 1]);
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        scanf("%lld", &mx[p]);
        hist[p] = mx[p];
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    up(p);
}
void apply(int p, tag v)
{
    long long w = mx[p] + v.high;
    hist[p] = v.reset ? w : max(hist[p], w);
    mx[p] += v.sum;
    tag &u = t[p];
    long long h = u.sum + v.high;
    u.high = v.reset ? h : max(u.high, h);
    u.sum += v.sum;
    u.reset |= v.reset;
}
void push(int p)
{
    apply(p * 2, t[p]);
    apply(p * 2 + 1, t[p]);
    t[p] = {};
}
void change(int p, int l, int r, int x, int y, tag v)
{
    if (x <= l && r <= y)
    {
        apply(p, v);
        return;
    }
    push(p);
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, y, v);
    if (y > mid)
        change(p * 2 + 1, mid + 1, r, x, y, v);
    up(p);
}
long long query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return hist[p];
    push(p);
    int mid = (l + r) / 2;
    long long ans = LLONG_MIN;
    if (x <= mid)
        ans = max(ans, query(p * 2, l, mid, x, y));
    if (y > mid)
        ans = max(ans, query(p * 2 + 1, mid + 1, r, x, y));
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
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1)
        {
            int v;
            scanf("%d", &v);
            change(1, 1, n, l, r, {v, max(0, v), 0});
        }
        if (op == 2)
            change(1, 1, n, l, r, {0, 0, 1});
        if (op == 3)
            printf("%lld\n", query(1, 1, n, l, r));
    }
}
