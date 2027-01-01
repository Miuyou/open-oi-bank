#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
long long f[N], g[N], a[N], b[N];
int mod, ans[N];
void dfs(int x, int fa)
{
    f[x] = g[x] = 1;
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        f[x] = f[x] * (f[y] + g[y]) % mod;
        g[x] = g[x] * f[y] % mod;
    }
}
void solve(int x, int fa, long long u, long long w)
{
    ans[x] = w * g[x] % mod;
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        a[y] = u;
        b[y] = w;
        u = u * (f[y] + g[y]) % mod;
        w = w * f[y] % mod;
    }
    u = w = 1;
    for (auto it = v[x].rbegin(); it != v[x].rend(); ++it)
    {
        int y = *it;
        if (y == fa)
            continue;
        long long p = a[y] * u % mod, q = b[y] * w % mod;
        solve(y, x, (p + q) % mod, p);
        u = u * (f[y] + g[y]) % mod;
        w = w * f[y] % mod;
    }
}
int main()
{
    int n;
    cin >> n >> mod;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    solve(1, 0, 1, 1);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i < n ? ' ' : '\n');
}
