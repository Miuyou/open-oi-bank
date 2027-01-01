#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct tag
{
    long long sum, hi, lo, drop;
} t[N * 4];
long long gap[N * 4], ans[N * 4];
void apply(int p, tag b)
{
    ans[p] = max({ans[p], b.drop, gap[p] - b.lo});
    gap[p] = max(gap[p], b.hi) - b.sum;
    tag &a = t[p];
    a.drop = max({a.drop, b.drop, a.hi - a.sum - b.lo});
    a.hi = max(a.hi, a.sum + b.hi);
    a.lo = min(a.lo, a.sum + b.lo);
    a.sum += b.sum;
}
void push(int p)
{
    apply(p * 2, t[p]);
    apply(p * 2 + 1, t[p]);
    t[p] = {};
}
void change(int p, int l, int r, int x, int y, int v)
{
    if (x <= l && r <= y)
    {
        apply(p, {v, max(0, v), min(0, v), max(0, -v)});
        return;
    }
    push(p);
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, y, v);
    if (y > mid)
        change(p * 2 + 1, mid + 1, r, x, y, v);
    gap[p] = max(gap[p * 2], gap[p * 2 + 1]);
    ans[p] = max(ans[p * 2], ans[p * 2 + 1]);
}
long long query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return ans[p];
    push(p);
    int mid = (l + r) / 2;
    long long res = 0;
    if (x <= mid)
        res = max(res, query(p * 2, l, mid, x, y));
    if (y > mid)
        res = max(res, query(p * 2 + 1, mid + 1, r, x, y));
    return res;
}
int main()
{
    int n, q;
    cin >> n >> q;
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
            printf("%lld\n", query(1, 1, n, l, r));
    }
}
