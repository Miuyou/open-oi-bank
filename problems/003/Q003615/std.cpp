#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Event
{
    int len, x, y, id;
    bool operator<(const Event &v) const
    {
        if (len != v.len)
            return len > v.len;
        return id < v.id;
    }
} a[N], tmp[N];
int m, b[N], bit[N], ans[N];
void add(int x, int d)
{
    for (int i = x; i <= m; i += i & -i)
        bit[i] += d;
}
int query(int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += bit[i];
    return s;
}
void solve(int l, int r)
{
    if (l == r)
        return;
    int mid = (l + r) / 2;
    solve(l, mid);
    solve(mid + 1, r);
    int i = l;
    for (int j = mid + 1; j <= r; ++j)
    {
        if (!a[j].id)
            continue;
        while (i <= mid && a[i].x <= a[j].x)
        {
            if (!a[i].id)
                add(a[i].y, 1);
            ++i;
        }
        ans[a[j].id] += query(a[j].y);
    }
    for (int k = l; k < i; ++k)
        if (!a[k].id)
            add(a[k].y, -1);
    i = l;
    int j = mid + 1;
    for (int k = l; k <= r; ++k)
    {
        if (j > r || (i <= mid && a[i].x <= a[j].x))
            tmp[k] = a[i++];
        else
            tmp[k] = a[j++];
    }
    for (int k = l; k <= r; ++k)
        a[k] = tmp[k];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        a[i] = {r - l + 1, l, -r, 0};
    }
    int t = n;
    for (int i = 1; i <= q; ++i)
    {
        int l, r, k;
        scanf("%d%d%d", &l, &r, &k);
        if (r - l + 1 >= k)
            a[++t] = {k, r - k + 1, -(l + k - 1), i};
    }
    for (int i = 1; i <= t; ++i)
        b[i] = a[i].y;
    sort(b + 1, b + t + 1);
    m = unique(b + 1, b + t + 1) - b - 1;
    for (int i = 1; i <= t; ++i)
        a[i].y = lower_bound(b + 1, b + m + 1, a[i].y) - b;
    sort(a + 1, a + t + 1);
    solve(1, t);
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
