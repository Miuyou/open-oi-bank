#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
int a[N], f[N][2], g[N][2];
void dfs(int x, int fa)
{
    f[x][a[x]] = 1;
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        for (int i = 0; i < 2; ++i)
            f[x][i ^ a[x]] += f[y][i];
    }
}
void solve(int x, int fa)
{
    for (int i = 0; i < 2; ++i)
        g[x][i] += f[x][i];
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        for (int i = 0; i < 2; ++i)
            g[y][i ^ a[y]] = g[x][i] - f[y][i ^ a[x]];
        solve(y, x);
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    solve(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", g[i][1], i < n ? ' ' : '\n');
}
