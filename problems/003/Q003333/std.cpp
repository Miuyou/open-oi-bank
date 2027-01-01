#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int y, a, b;
};
vector<edge> v[N];
int n, sz[N];
long long f[N];
void dfs(int x, int fa)
{
    sz[x] = 1;
    for (auto e : v[x])
    {
        int y = e.y;
        if (y == fa)
            continue;
        dfs(y, x);
        sz[x] += sz[y];
        f[1] += 1LL * sz[y] * e.a;
    }
}
void solve(int x, int fa)
{
    for (auto e : v[x])
    {
        int y = e.y;
        if (y == fa)
            continue;
        f[y] = f[x] - 1LL * sz[y] * e.a + 1LL * (n - sz[y]) * e.b;
        solve(y, x);
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int x, y, a, b;
        scanf("%d%d%d%d", &x, &y, &a, &b);
        v[x].push_back({y, a, b});
        v[y].push_back({x, b, a});
    }
    dfs(1, 0);
    solve(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", f[i], i < n ? ' ' : '\n');
}
