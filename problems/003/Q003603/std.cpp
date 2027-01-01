#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct Query
{
    int l, r, k, id;
} ask[N], tmp[N];
pair<int, int> a[N];
int n, bit[N], ans[N];
void add(int x, int d)
{
    for (int i = x; i <= n; i += i & -i)
        bit[i] += d;
}
int query(int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += bit[i];
    return s;
}
void solve(int l, int r, int x, int y)
{
    if (x > y)
        return;
    if (l == r)
    {
        for (int i = x; i <= y; ++i)
            ans[ask[i].id] = a[l].first;
        return;
    }
    int mid = (l + r) / 2;
    for (int i = l; i <= mid; ++i)
        add(a[i].second, 1);
    int u = x, v = y;
    for (int i = x; i <= y; ++i)
    {
        auto t = ask[i];
        int c = query(t.r) - query(t.l - 1);
        if (t.l > t.r)
            c += query(n);
        if (t.k <= c)
            tmp[u++] = t;
        else
        {
            t.k -= c;
            tmp[v--] = t;
        }
    }
    for (int i = l; i <= mid; ++i)
        add(a[i].second, -1);
    for (int i = x; i <= y; ++i)
        ask[i] = tmp[i];
    solve(l, mid, x, u - 1);
    solve(mid + 1, r, u, y);
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i].first);
        a[i].second = i;
    }
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d%d", &ask[i].l, &ask[i].r, &ask[i].k);
        ask[i].id = i;
    }
    solve(1, n, 1, q);
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
