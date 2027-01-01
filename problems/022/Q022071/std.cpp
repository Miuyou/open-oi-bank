#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
vector<int> g[N];
bool vis[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int ans = 0;
    long long ways = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        bool cycle = true;
        vector<int> q = {i};
        vis[i] = true;
        for (int j = 0; j < int(q.size()); ++j)
        {
            int u = q[j];
            if (g[u].size() != 2)
                cycle = false;
            for (int v : g[u])
            {
                if (!vis[v])
                {
                    vis[v] = true;
                    q.push_back(v);
                }
            }
        }
        int k = q.size(), c;
        ans += k / 2;
        if (cycle)
            c = k % 2 ? k : 2;
        else
            c = k % 2 ? (k + 1) / 2 : 1;
        ways = ways * c % mod;
    }
    cout << ans << " " << ways;
}
