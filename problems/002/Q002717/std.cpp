#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int d[N], l[N], r[N], tot, f[18][N], w[N];
long long s[N];
void dfs(int x, int fa)
{
    l[x] = ++tot;
    f[0][x] = fa;
    d[x] = d[fa] + 1;
    s[x] = s[fa] + w[x];
    for (int j = 1; j < 18; ++j)
        f[j][x] = f[j - 1][f[j - 1][x]];
    for (auto y : v[x])
        dfs(y, x);
    r[x] = tot;
}
int lca(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (d[f[i][x]] >= d[y])
            x = f[i][x];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
    {
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    }
    return f[0][x];
}
long long dis(int x, int y)
{
    return s[x] + s[y] - 2 * s[lca(x, y)];
}
bool in(int x, int c)
{
    return l[c] <= l[x] && l[x] <= r[c];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d%d", &p, &w[i]);
        v[p].push_back(i);
    }
    dfs(1, 0);
    while (q--)
    {
        int c, x, y, t, a, b;
        scanf("%d%d%d%d%d%d", &c, &x, &y, &t, &a, &b);
        if (in(a, c) == in(b, c))
            printf("%lld\n", dis(a, b));
        else
        {
            if (in(a, c) != in(x, c))
                swap(x, y);
            printf("%lld\n", dis(a, x) + t + dis(y, b));
        }
    }
}
