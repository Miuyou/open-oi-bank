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
int fa[N], root[N], h[N], v[N], tot;
ll ans[N];
int make(int l, int r, int x)
{
    int p = ++tot;
    a[p].cnt = 1;
    a[p].sum = v[x];
    if (l == r)
        return p;
    int m = (l + r) / 2;
    if (x <= m)
        a[p].l = make(l, m, x);
    else
        a[p].r = make(m + 1, r, x);
    return p;
}
ll diff(int x, int y)
{
    return a[x].cnt * a[y].sum - a[y].cnt * a[x].sum;
}
int join(int x, int y, ll &s)
{
    if (!x || !y)
        return x + y;
    s += diff(a[x].l, a[y].r) + diff(a[y].l, a[x].r);
    a[x].l = join(a[x].l, a[y].l, s);
    a[x].r = join(a[x].r, a[y].r, s);
    a[x].cnt += a[y].cnt;
    a[x].sum += a[y].sum;
    return x;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> fa[i] >> h[i];
        v[i] = h[i];
    }
    sort(v + 1, v + n + 1);
    int m = unique(v + 1, v + n + 1) - v - 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = lower_bound(v + 1, v + m + 1, h[i]) - v;
        root[i] = make(1, m, x);
    }
    for (int i = n; i > 1; --i)
    {
        int p = fa[i];
        root[p] = join(root[p], root[i], ans[p]);
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
