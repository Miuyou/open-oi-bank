#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
long long f[N], g[N];
void dfs(int x, int fa)
{
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        f[x] += max(0LL, f[y]);
    }
}
void solve(int x, int fa)
{
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        g[y] = f[y] + max(0LL, g[x] - max(0LL, f[y]));
        solve(y, x);
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &f[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    g[1] = f[1];
    solve(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", g[i], i < n ? ' ' : '\n');
}
