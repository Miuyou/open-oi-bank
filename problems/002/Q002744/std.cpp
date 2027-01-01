#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int d[N], f[18][N];
void dfs(int x, int p)
{
    d[x] = d[p] + 1;
    f[0][x] = p;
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
void init(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d", &p);
        v[p].push_back(i);
    }
    dfs(1, 0);
}
int dis(int x, int y)
{
    return d[x] + d[y] - 2 * d[lca(x, y)];
}
int jump(int x, int k)
{
    for (int i = 0; k; ++i, k >>= 1)
        if (k & 1)
            x = f[i][x];
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    init(n);
    while (q--)
    {
        int s, t, x, R;
        scanf("%d%d%d%d", &s, &t, &x, &R);
        int z = lca(s, t), D = d[s] + d[t] - 2 * d[z];
        int u = dis(x, s), vlen = dis(x, t);
        int h = (u + vlen - D) / 2;
        if (h > R)
        {
            puts("-1 0");
            continue;
        }
        int a = u - h, b = R - h;
        int l = max(0, a - b), r = min(D, a + b);
        int y = l <= d[s] - d[z] ? jump(s, l) : jump(t, D - l);
        printf("%d %d\n", y, r - l + 1);
    }
}
