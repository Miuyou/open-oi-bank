#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct edge
{
    int u, v, w;
} e[N];
int f[N], sz[N], a[N], b[N];
long long s[N], t[N];
int find(int x)
{
    if (x == f[x])
        return x;
    return f[x] = find(f[x]);
}
int build(int n, int m, int p[], long long sum[])
{
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= m; ++i)
        cin >> e[i].u >> e[i].v >> e[i].w;
    sort(e + 1, e + m + 1, [](edge x, edge y)
         { return x.w < y.w; });
    int h = 0;
    for (int i = 1; i <= m; ++i)
    {
        int x = find(e[i].u), y = find(e[i].v);
        if (x == y)
            continue;
        if (sz[x] < sz[y])
            swap(x, y);
        f[y] = x;
        sz[x] += sz[y];
        p[++h] = e[i].w;
        sum[h] = sum[h - 1] + p[h];
    }
    return h;
}
int bound(int l, int r, int k, bool strict)
{
    while (l < r)
    {
        int mid = (l + r) / 2;
        int d = a[mid + 1] - b[k - mid];
        if (d > 0 || (!strict && d == 0))
            r = mid;
        else
            l = mid + 1;
    }
    return l;
}
int main()
{
    int n1, m1, n2, m2, q;
    cin >> n1 >> m1 >> n2 >> m2 >> q;
    int x = build(n1, m1, a, s);
    int y = build(n2, m2, b, t);
    while (q--)
    {
        int k, l, r;
        cin >> k >> l >> r;
        l = max(l, k - y);
        r = min(r, x);
        if (l > r)
        {
            cout << "-1 0\n";
            continue;
        }
        int u = bound(l, r, k, false);
        int v = bound(l, r, k, true);
        cout << s[u] + t[k - u] << " " << v - u + 1 << "\n";
    }
}
