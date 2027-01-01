#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[N], sz[N], root[N], l[N], r[N], d[N];
long long w[N];
int findroot(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = findroot(fa[x]);
}
int first(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (w[x] != w[y])
        return w[x] < w[y] ? x : y;
    return min(x, y);
}
int join(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (first(x, y) == y)
        swap(x, y);
    r[x] = join(r[x], y);
    if (d[l[x]] < d[r[x]])
        swap(l[x], r[x]);
    d[x] = d[r[x]] + 1;
    return x;
}
int poproot(int x)
{
    return join(l[x], r[x]);
}
long long hire(int x, int y, long long b)
{
    x = findroot(x);
    y = findroot(y);
    if (x == y || !root[x] || !root[y])
        return -1;
    if (sz[x] < sz[y])
        swap(x, y);
    int u = root[x], v = root[y];
    int z = first(first(l[u], r[u]), first(l[v], r[v]));
    if (!z)
        return -1;
    long long s = w[u] + w[v] + w[z];
    if (s > b)
        return -1;
    fa[y] = x;
    sz[x] += sz[y];
    root[x] = poproot(join(poproot(u), poproot(v)));
    return s;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x;
        cin >> x >> w[i];
        d[i] = 1;
        root[x] = join(root[x], i);
    }
    while (q--)
    {
        int x, y;
        long long b;
        cin >> x >> y >> b;
        cout << hire(x, y, b) << "\n";
    }
}
