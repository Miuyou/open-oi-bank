#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct rec
{
    long long v, cnt;
};
struct node
{
    long long sum;
    rec pre, suf, ans;
} t[N * 4];
rec best(rec x, rec y)
{
    if (x.v > y.v)
        return x;
    if (x.v < y.v)
        return y;
    return {x.v, x.cnt + y.cnt};
}
void setval(int p, int v)
{
    rec a = {v, 1};
    t[p] = {v, a, a, a};
}
void up(int p)
{
    node a = t[p * 2], b = t[p * 2 + 1];
    t[p].sum = a.sum + b.sum;
    t[p].pre = best(a.pre, {a.sum + b.pre.v, b.pre.cnt});
    t[p].suf = best(b.suf, {b.sum + a.suf.v, a.suf.cnt});
    rec c = {a.suf.v + b.pre.v, a.suf.cnt * b.pre.cnt};
    t[p].ans = best(best(a.ans, b.ans), c);
}
void build(int p, int l, int r)
{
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
    up(p);
}
void change(int p, int l, int r, int x, int v)
{
    if (l == r)
    {
        setval(p, v);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, v);
    else
        change(p * 2 + 1, mid + 1, r, x, v);
    up(p);
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int i, x;
        scanf("%d%d", &i, &x);
        change(1, 1, n, i, x);
        printf("%lld %lld\n", t[1].ans.v, t[1].ans.cnt);
    }
}
