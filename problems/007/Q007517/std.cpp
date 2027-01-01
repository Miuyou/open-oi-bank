#include <bits/stdc++.h>
using namespace std;
const int N = 100005, M = 2000005;
int n, p[N], a[N], rt[N], ls[M], rs[M], tot;
long long w[N], f[N], mx[M];
int merge(int x, int y, int l, int r)
{
    if (!x || !y)
        return x + y;
    if (l == r)
    {
        mx[x] = max(mx[x], mx[y]);
        return x;
    }
    int mid = (l + r) / 2;
    ls[x] = merge(ls[x], ls[y], l, mid);
    rs[x] = merge(rs[x], rs[y], mid + 1, r);
    mx[x] = max(mx[ls[x]], mx[rs[x]]);
    return x;
}
void add(int &x, int l, int r, int k, long long v)
{
    if (!x)
        x = ++tot;
    mx[x] = max(mx[x], v);
    if (l == r)
        return;
    int mid = (l + r) / 2;
    if (k <= mid)
        add(ls[x], l, mid, k, v);
    else
        add(rs[x], mid + 1, r, k, v);
}
long long query(int x, int l, int r, int k)
{
    if (!x || r < k)
        return 0;
    if (l >= k)
        return mx[x];
    int mid = (l + r) / 2;
    return max(query(ls[x], l, mid, k), query(rs[x], mid + 1, r, k));
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 2; i <= n; ++i)
        cin >> p[i];
    for (int i = n; i >= 1; --i)
    {
        f[i] = w[i] + query(rt[i], 1, n, a[i] + 1);
        add(rt[i], 1, n, a[i], f[i]);
        if (p[i])
            rt[p[i]] = merge(rt[p[i]], rt[i], 1, n);
    }
    for (int i = 1; i <= n; ++i)
        cout << f[i] << (i == n ? '\n' : ' ');
}
