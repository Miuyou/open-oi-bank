#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int a[N];
long long f[N];
void dfs(int x, int fa)
{
    if (a[x])
    {
        f[x] = inf;
        return;
    }
    for (auto e : v[x])
    {
        int y = e.y;
        if (y == fa)
            continue;
        dfs(y, x);
        f[x] += min(f[y], 1LL * e.w);
    }
}
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dfs(s, 0);
    if (f[s] == inf)
        cout << -1;
    else
        cout << f[s];
}
