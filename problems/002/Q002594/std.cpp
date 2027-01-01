#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int mn[N * 4], tag[N * 4];
void build(int p, int l, int r)
{
    if (l == r)
    {
        scanf("%d", &mn[p]);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    mn[p] = min(mn[p * 2], mn[p * 2 + 1]);
}
void add(int p, int v)
{
    mn[p] += v;
    tag[p] += v;
}
void down(int p)
{
    if (!tag[p])
        return;
    add(p * 2, tag[p]);
    add(p * 2 + 1, tag[p]);
    tag[p] = 0;
}
void change(int p, int l, int r, int x, int y, int v)
{
    if (x <= l && r <= y)
    {
        add(p, v);
        return;
    }
    down(p);
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, y, v);
    if (y > mid)
        change(p * 2 + 1, mid + 1, r, x, y, v);
    mn[p] = min(mn[p * 2], mn[p * 2 + 1]);
}
int query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return mn[p];
    down(p);
    int mid = (l + r) / 2, ans = INT_MAX;
    if (x <= mid)
        ans = min(ans, query(p * 2, l, mid, x, y));
    if (y > mid)
        ans = min(ans, query(p * 2 + 1, mid + 1, r, x, y));
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int l, r, k;
        scanf("%d%d%d", &l, &r, &k);
        int v = query(1, 1, n, l, r);
        if (v >= k)
        {
            change(1, 1, n, l, r, -k);
            printf("1 %d\n", v - k);
        }
        else
            printf("0 %d\n", v);
    }
}
