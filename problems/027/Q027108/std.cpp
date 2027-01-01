#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct cluster
{
    int u, v, s;
    long long d, l, r, w;
} a[N];
int fa[N], ls[N], rs[N];
long long ans;

long long sum(int i, int x)
{
    return a[i].u == x ? a[i].l : a[i].r;
}

bool has(int i, int x)
{
    return a[i].u == x || a[i].v == x;
}

long long dist(int i, int j, int x, int z)
{
    if (x == z)
        return 0;
    return has(i, x) ? a[i].d : a[j].d;
}

long long get(int i, int j, int x, int z)
{
    if (!has(i, x))
        swap(i, j);
    return sum(i, x) + (a[j].s - 1) * dist(i, j, x, z) + sum(j, z);
}

void join(int t, int i, int j, int u, int v)
{
    int z = has(j, a[i].u) ? a[i].u : a[i].v;
    long long w = a[i].w + a[j].w + (a[j].s - 1) * sum(i, z) + (a[i].s - 1) * sum(j, z);
    long long d = dist(i, j, u, z) + dist(i, j, v, z);
    a[t] = {u, v, a[i].s + a[j].s - 1, d, get(i, j, u, z), get(i, j, v, z), w};
    ls[t] = i;
    rs[t] = j;
    fa[i] = fa[j] = t;
    ans += w - a[i].w - a[j].w;
}

void cut(int e)
{
    int x = e;
    while (fa[x])
        x = fa[x];
    ans -= a[x].w;
    x = e;
    while (fa[x])
    {
        int p = fa[x], y = ls[p] == x ? rs[p] : ls[p];
        ans += a[y].w;
        fa[x] = fa[y] = 0;
        x = p;
    }
}

int main()
{
    int n, q;
    cin >> n >> q;
    for (int t = 1; t <= q; ++t)
    {
        int op, x, y, w, i, j;
        cin >> op;
        if (op == 1)
        {
            cin >> x >> y >> w;
            a[t] = {x, y, 2, w, w, w, w};
            ans += w;
        }
        else if (op == 2)
        {
            cin >> i >> j >> x >> y;
            join(t, i, j, x, y);
        }
        else
        {
            cin >> i;
            cut(i);
        }
        cout << ans << "\n";
    }
}
