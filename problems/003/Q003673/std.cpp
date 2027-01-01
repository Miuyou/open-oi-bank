#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long d[N], g;
bool vis[N];
void dfs(int x)
{
    vis[x] = true;
    for (auto e : v[x])
    {
        int y = e.y;
        if (!vis[y])
        {
            d[y] = d[x] + e.w;
            dfs(y);
        }
        else
            g = gcd(g, abs(d[x] + e.w - d[y]));
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, -w});
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!vis[i])
            dfs(i);
    }
    if (!g)
        cout << "INF";
    else
        cout << (g == 1 ? -1 : g);
}
