#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long f[N];
void dfs(int x, int fa)
{
    for (auto e : v[x])
    {
        if (e.y == fa)
            continue;
        if (e.w < 0)
            f[1] -= e.w;
        dfs(e.y, x);
    }
}
void solve(int x, int fa)
{
    for (auto e : v[x])
    {
        if (e.y == fa)
            continue;
        f[e.y] = f[x] + e.w;
        solve(e.y, x);
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, -w});
    }
    dfs(1, 0);
    solve(1, 0);
    long long ans = *min_element(f + 1, f + n + 1);
    cout << ans << "\n";
    int last = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (f[i] != ans)
            continue;
        if (last)
            putchar(' ');
        printf("%d", i);
        last = i;
    }
    puts("");
}
