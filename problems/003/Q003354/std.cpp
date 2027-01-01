#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
long long f[N], g[N], F[N], G[N];
void dfs(int x, int fa)
{
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        f[x] += max(f[y], g[y]);
        g[x] += f[y];
    }
}
void solve(int x, int fa)
{
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        long long t = F[x] - max(f[y], g[y]);
        G[y] = g[y] + t;
        F[y] = f[y] + max(t, G[x] - f[y]);
        solve(y, x);
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &g[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    F[1] = f[1];
    G[1] = g[1];
    solve(1, 0);
    for (int i = 1; i <= n; ++i)
    {
        if (F[i] == G[i])
            putchar('S');
        else
            putchar(F[i] < G[i] ? 'A' : 'N');
    }
}
