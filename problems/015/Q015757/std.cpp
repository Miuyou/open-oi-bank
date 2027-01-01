#include <bits/stdc++.h>
using namespace std;
const int N = 360;
int n;
vector<int> a[N], g[N];
bool vis[N];
void build(int k)
{
    for (int i = 1; i <= n; ++i)
        g[i].clear();
    for (int i = 2; i <= n; ++i)
    {
        for (int j = 0; j < k && j < int(a[i].size()); ++j)
            g[a[i][j]].push_back(i);
    }
}
void dfs(int u, int ban)
{
    vis[u] = true;
    for (int v : g[u])
        if (v != ban && !vis[v])
            dfs(v, ban);
}
bool check(int k)
{
    build(k);
    fill(vis, vis + N, false);
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
            return false;
    return true;
}
int main()
{
    cin >> n;
    for (int i = 2; i <= n; ++i)
    {
        int d;
        cin >> d;
        while (d--)
        {
            int x;
            cin >> x;
            a[i].push_back(x);
        }
    }
    if (!check(n - 1))
    {
        cout << "-1 0";
        return 0;
    }
    int l = 1, r = n - 1;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    build(l);
    int ans = 0;
    for (int i = 2; i <= n; ++i)
    {
        fill(vis, vis + N, false);
        dfs(1, i);
        for (int j = 0; j < l && j < int(a[i].size()); ++j)
        {
            if (vis[a[i][j]])
                ++ans;
        }
    }
    cout << l << " " << ans;
}
