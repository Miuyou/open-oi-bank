#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
int n, sz[N];
long long s[N], f[N], g[N];
void dfs(int x, int fa, int d)
{
    sz[x] = 1;
    f[1] += d;
    g[1] += 1LL * d * d;
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x, d + 1);
        sz[x] += sz[y];
        s[x] += s[y] + sz[y];
    }
}
void solve(int x, int fa)
{
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        long long t = s[y] + sz[y];
        f[y] = f[x] + n - 2 * sz[y];
        g[y] = g[x] + n + 2 * (f[x] - 2 * t);
        solve(y, x);
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0, 0);
    solve(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", g[i], i < n ? ' ' : '\n');
}
