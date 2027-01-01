#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;
vector<int> v[N];
bool vis[N];
int dfs(int x)
{
    vis[x] = 1;
    int s = v[x].size() % 2;
    for (int y : v[x])
        if (!vis[y])
            s += dfs(y);
    return s;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        if (!vis[i] && !v[i].empty())
            ans += max(1, dfs(i) / 2);
    cout << ans;
}
