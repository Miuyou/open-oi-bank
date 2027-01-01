#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int fa[N], sz[N];
ll d[N], l[N], r[N];
int findroot(int x)
{
    if (x == fa[x])
        return x;
    int p = fa[x];
    fa[x] = findroot(p);
    d[x] += d[p];
    return fa[x];
}
bool acceptrecord(int u, int v, ll w)
{
    int x = findroot(u), y = findroot(v);
    ll k = w + d[u] - d[v];
    if (x == y)
        return k == 0;
    if (sz[x] < sz[y])
    {
        swap(x, y);
        k = -k;
    }
    ll a = max(l[x], l[y] - k), b = min(r[x], r[y] - k);
    if (a > b)
        return false;
    l[x] = a;
    r[x] = b;
    fa[y] = x;
    d[y] = k;
    sz[x] += sz[y];
    return true;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i] >> r[i];
        fa[i] = i;
        sz[i] = 1;
    }
    while (q--)
    {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        bool ok = acceptrecord(u, v, w);
        int x = findroot(v);
        cout << ok << " " << l[x] + d[v] << " " << r[x] + d[v] << "\n";
    }
}
