#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int to[N], deg[N];
vector<int> rev[N];
bool vis[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u;
        cin >> u >> to[i];
        ++deg[u];
    }
    for (int i = 2; i <= n; ++i)
    {
        int f;
        cin >> f;
        rev[to[f]].push_back(i);
    }
    queue<int> q;
    q.push(1);
    vis[1] = true;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : rev[x])
            if (!vis[y])
            {
                vis[y] = true;
                q.push(y);
            }
    }
    long long ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (!vis[i])
        {
            cout << 0;
            return 0;
        }
        int k = deg[i] - (i != 1);
        for (int j = 2; j <= k; ++j)
            ans = ans * j % mod;
    }
    cout << ans;
}
