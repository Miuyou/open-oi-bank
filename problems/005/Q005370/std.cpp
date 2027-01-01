#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N], u[N];
bool vis[N];
int dfs(int x, bool all)
{
    int s = 1;
    vis[x] = 1;
    for (int y : v[x])
        if (!vis[y])
            s += dfs(y, all);
    if (all)
        for (int y : u[x])
            if (!vis[y])
                s += dfs(y, all);
    return s;
}
int main()
{
    int t;
    cin >> n >> m >> t;
    for (int i = 1; i <= m; ++i)
    {
        int k, x, y;
        cin >> k >> x >> y;
        if (k)
            v[x].push_back(y);
        else
        {
            u[x].push_back(y);
            u[y].push_back(x);
        }
    }
    cout << dfs(t, 0) << " ";
    memset(vis, 0, sizeof(vis));
    cout << dfs(t, 1);
}
