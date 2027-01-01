#include <bits/stdc++.h>
using namespace std;
const int N = 100005, M = 2400005;
const long long inf = 4000000000000000000LL;
int n, p[N], x[N], rt[N], ls[M], rs[M], id[M], tot;
long long c[N], f[N], slope[N], inter[N];
long long value(int u, int z)
{
    return slope[u] * z + inter[u];
}
int add(int old, int l, int r, int u)
{
    int t = ++tot;
    ls[t] = ls[old];
    rs[t] = rs[old];
    id[t] = id[old];
    int mid = (l + r) / 2;
    if (value(u, mid) < value(id[t], mid))
        swap(u, id[t]);
    if (l == r)
        return t;
    if (value(u, l) < value(id[t], l))
        ls[t] = add(ls[t], l, mid, u);
    else if (value(u, r) < value(id[t], r))
        rs[t] = add(rs[t], mid + 1, r, u);
    return t;
}
long long query(int t, int l, int r, int z)
{
    if (!t)
        return inf;
    long long ans = value(id[t], z);
    if (l == r)
        return ans;
    int mid = (l + r) / 2;
    if (z <= mid)
        return min(ans, query(ls[t], l, mid, z));
    return min(ans, query(rs[t], mid + 1, r, z));
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    rt[0] = add(0, 0, 1000000, 0);
    for (int i = 2; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
    {
        f[i] = c[i] + 1LL * x[i] * x[i] + query(rt[p[i]], 0, 1000000, x[i]);
        slope[i] = -2LL * x[i];
        inter[i] = f[i] + 1LL * x[i] * x[i];
        rt[i] = add(rt[p[i]], 0, 1000000, i);
        cout << f[i] << (i == n ? '\n' : ' ');
    }
}
