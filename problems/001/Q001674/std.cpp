#include <bits/stdc++.h>
using namespace std;
vector<pair<int, int>> e[35];
bool vis[20];
int t;
long long ans;
void dfs(int u, int d)
{
    if (u == t && d)
        ans++;
    for (auto [v, id] : e[u])
    {
        if (vis[id])
            continue;
        vis[id] = true;
        dfs(v, d + 1);
        vis[id] = false;
    }
}
int main()
{
    int n, m, s;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back({v, i});
        e[v].push_back({u, i});
    }
    dfs(s, 0);
    cout << ans;
}
