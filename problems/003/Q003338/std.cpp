#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int k;
vector<int> v[N];
long long f[N][31], g[N][31];
void dfs(int x, int fa)
{
    for (int y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        for (int j = 1; j <= k; ++j)
            f[x][j] += f[y][j - 1];
    }
}
void solve(int x, int fa)
{
    for (int y : v[x])
    {
        if (y == fa)
            continue;
        g[y][0] = f[y][0];
        for (int j = 1; j <= k; ++j)
        {
            g[y][j] = f[y][j] + g[x][j - 1];
            if (j >= 2)
                g[y][j] -= f[y][j - 2];
        }
        solve(y, x);
    }
}
int main()
{
    int n;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> f[i][0];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    copy(f[1], f[1] + k + 1, g[1]);
    solve(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", g[i][k], i < n ? ' ' : '\n');
}
