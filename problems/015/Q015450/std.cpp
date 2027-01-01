#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[18][N], dep[N];
void build(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        cin >> fa[0][i];
        dep[i] = dep[fa[0][i]] + 1;
    }
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n; ++i)
            fa[j][i] = fa[j - 1][fa[j - 1][i]];
    }
}
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    int d = dep[x] - dep[y];
    for (int j = 0; j < 18; ++j)
        if (d >> j & 1)
            x = fa[j][x];
    if (x == y)
        return x;
    for (int j = 17; j >= 0; --j)
    {
        if (fa[j][x] != fa[j][y])
        {
            x = fa[j][x];
            y = fa[j][y];
        }
    }
    return fa[0][x];
}
int cnt[N], endpoint[N], ans[N];
long long sum[N], out[N];
void add(int x, int d, int i)
{
    cnt[x] += d;
    sum[x] += d * i;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(n);
    for (int i = 1; i <= q; ++i)
    {
        int u, v;
        cin >> u >> v;
        int x = lca(u, v);
        add(u, 1, i);
        add(v, 1, i);
        add(x, -1, i);
        if (fa[0][x])
            add(fa[0][x], -1, i);
        ++endpoint[u];
        ++endpoint[v];
        out[u] += i;
        out[v] += i;
    }
    for (int i = n; i >= 2; --i)
    {
        cnt[fa[0][i]] += cnt[i];
        sum[fa[0][i]] += sum[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        if (cnt[i] - endpoint[i] == 1)
            ++ans[sum[i] - out[i]];
    }
    for (int i = 1; i <= q; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << ans[i];
    }
}
