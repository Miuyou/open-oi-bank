#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
vector<int> v[N];
long long f[N][2];
int g[N][2];
int ways(int x)
{
    if (f[x][0] == f[x][1])
        return (g[x][0] + g[x][1]) % mod;
    return g[x][f[x][1] > f[x][0]];
}
void dfs(int x, int fa)
{
    g[x][0] = 1;
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        f[x][1] += f[y][0];
        g[x][1] = 1LL * g[x][1] * g[y][0] % mod;
        f[x][0] += max(f[y][0], f[y][1]);
        g[x][0] = 1LL * g[x][0] * ways(y) % mod;
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%d", &f[i][1], &g[i][1]);
        g[i][1] %= mod;
    }
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    cout << max(f[1][0], f[1][1]) << " " << ways(1);
}
