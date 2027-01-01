#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int f[18][N], d[N];
long long s[2][N], ed[2][N];
void dfs(int x, int fa)
{
    f[0][x] = fa;
    d[x] = d[fa] + 1;
    for (int j = 1; j < 18; ++j)
        f[j][x] = f[j - 1][f[j - 1][x]];
    for (int y : v[x])
        dfs(y, x);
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
void work(int x)
{
    for (int y : v[x])
    {
        work(y);
        s[0][x] += s[0][y];
        s[1][x] += s[1][y];
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d", &p);
        v[p].push_back(i);
    }
    dfs(1, 0);
    while (q--)
    {
        int x, y, w, b;
        scanf("%d%d%d%d", &x, &y, &w, &b);
        if (x == y)
            continue;
        int z = lca(x, y), c = (d[x] + b) % 2;
        s[c][x] += w;
        s[c][y] += w;
        s[c][z] -= w;
        s[c][f[0][z]] -= w;
        ed[c][x] += w;
        ed[c][y] += w;
    }
    work(1);
    for (int i = 1; i <= n; ++i)
    {
        int c = d[i] % 2;
        printf("%lld%c", s[c][i] - ed[c][i], i == n ? '\n' : ' ');
    }
}
