#include <bits/stdc++.h>
using namespace std;
const int N = 510;
int n, m;
vector<int> g[N];
bool vis[N];
bool check(int x)
{
    fill(vis, vis + n + 1, false);
    vector<int> q = {1};
    vis[1] = true;
    for (int i = 0; i < int(q.size()); ++i)
    {
        int u = q[i];
        if (u == x)
            continue;
        for (int v : g[u])
        {
            if (!vis[v])
            {
                vis[v] = true;
                q.push_back(v);
            }
        }
    }
    return int(q.size()) == n;
}
int main()
{
    cin >> n >> m;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += check(i);
    cout << ans;
}
