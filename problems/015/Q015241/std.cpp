#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 100010;
struct Node
{
    int l, r, cnt;
    ll sum;
};
Node a[N * 20];
int n, m, tot, root[N], fa[N], v[N], c[N], ans[N];
ll b[N], cost[N];
int make(int l, int r, int x)
{
    int p = ++tot;
    a[p].cnt = 1;
    a[p].sum = v[x];
    if (l == r)
        return p;
    int mid = (l + r) / 2;
    if (x <= mid)
        a[p].l = make(l, mid, x);
    else
        a[p].r = make(mid + 1, r, x);
    return p;
}
int join(int x, int y)
{
    if (!x || !y)
        return x + y;
    a[x].cnt += a[y].cnt;
    a[x].sum += a[y].sum;
    a[x].l = join(a[x].l, a[y].l);
    a[x].r = join(a[x].r, a[y].r);
    return x;
}
int choose(int p, int l, int r, ll &k)
{
    if (a[p].sum <= k)
    {
        k -= a[p].sum;
        return a[p].cnt;
    }
    if (l == r)
    {
        int t = k / v[l];
        k -= 1LL * t * v[l];
        return t;
    }
    int x = a[p].l, mid = (l + r) / 2;
    if (a[x].sum > k)
        return choose(x, l, mid, k);
    k -= a[x].sum;
    return a[x].cnt + choose(a[p].r, mid + 1, r, k);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> fa[i] >> c[i] >> b[i];
        v[i] = c[i];
    }
    sort(v + 1, v + n + 1);
    m = unique(v + 1, v + n + 1) - v - 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = lower_bound(v + 1, v + m + 1, c[i]) - v;
        root[i] = make(1, m, x);
    }
    for (int i = n; i; --i)
    {
        ll k = b[i];
        ans[i] = choose(root[i], 1, m, k);
        cost[i] = b[i] - k;
        if (fa[i])
            root[fa[i]] = join(root[fa[i]], root[i]);
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << " " << cost[i] << "\n";
}
