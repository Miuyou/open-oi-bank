#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct tag
{
    long long sum, high;
    int tim;
} t[N * 4];
long long a[N];
void apply(int p, tag v)
{
    if (t[p].sum + v.high > t[p].high)
    {
        t[p].high = t[p].sum + v.high;
        t[p].tim = v.tim;
    }
    t[p].sum += v.sum;
}
void push(int p)
{
    apply(p * 2, t[p]);
    apply(p * 2 + 1, t[p]);
    t[p] = {};
}
void change(int p, int l, int r, int x, int y, int v, int i)
{
    if (x <= l && r <= y)
    {
        apply(p, {v, max(0, v), i});
        return;
    }
    push(p);
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, y, v, i);
    if (y > mid)
        change(p * 2 + 1, mid + 1, r, x, y, v, i);
}
void print(int p, int l, int r)
{
    if (l == r)
    {
        printf("%lld %d\n", a[l] + t[p].high, t[p].tim);
        return;
    }
    push(p);
    int mid = (l + r) / 2;
    print(p * 2, l, mid);
    print(p * 2 + 1, mid + 1, r);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= q; ++i)
    {
        int l, r, v;
        scanf("%d%d%d", &l, &r, &v);
        change(1, 1, n, l, r, v, i);
    }
    print(1, 1, n);
}
