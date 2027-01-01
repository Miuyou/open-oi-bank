#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
vector<int> g[N];
int deg[N], vis[N], f[N], sum[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    vector<int> a = {1};
    vis[1] = 1;
    for (int i = 0; i < int(a.size()); ++i)
    {
        for (int v : g[a[i]])
        {
            ++deg[v];
            if (!vis[v])
            {
                vis[v] = 1;
                a.push_back(v);
            }
        }
    }
    queue<int> q;
    for (int u : a)
        if (!deg[u])
            q.push(u);
    f[1] = 1;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int v : g[u])
        {
            sum[v] = (sum[v] + 0LL + sum[u] + f[u]) % mod;
            f[v] = (f[v] + f[u]) % mod;
            if (--deg[v] == 0)
                q.push(v);
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (deg[i])
            cout << "-1 -1\n";
        else
            cout << f[i] << " " << sum[i] << "\n";
    }
}
