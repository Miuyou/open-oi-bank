#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int n, m, a[N], b[N], lo[N], hi[N], ans[N];
struct node
{
    int l, r;
} tr[N * 4];
node join(node x, node y)
{
    return {min(x.l, y.l), max(x.r, y.r)};
}
void build(int u, int l, int r)
{
    if (l == r)
    {
        tr[u] = {lo[l], hi[l]};
        return;
    }
    int mid = (l + r) / 2;
    build(u * 2, l, mid);
    build(u * 2 + 1, mid + 1, r);
    tr[u] = join(tr[u * 2], tr[u * 2 + 1]);
}
node query(int u, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return tr[u];
    int mid = (l + r) / 2;
    if (y <= mid)
        return query(u * 2, l, mid, x, y);
    if (x > mid)
        return query(u * 2 + 1, mid + 1, r, x, y);
    return join(query(u * 2, l, mid, x, y), query(u * 2 + 1, mid + 1, r, x, y));
}
void solve(int l, int r, int d)
{
    if (l > r)
        return;
    node t = query(1, 1, m, l, r);
    int p = a[d % 2 ? t.l : t.r];
    ans[p] = d;
    solve(l, p - 1, d + 1);
    solve(p + 1, r, d + 1);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1);
    m = unique(b + 1, b + n + 1) - b - 1;
    for (int i = 1; i <= n; ++i)
    {
        a[i] = lower_bound(b + 1, b + m + 1, a[i]) - b;
        if (!lo[a[i]])
            lo[a[i]] = i;
        hi[a[i]] = i;
    }
    build(1, 1, m);
    solve(1, m, 1);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[a[i]], i == n ? '\n' : ' ');
}
