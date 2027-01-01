#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;
bool vis[N];
vector<int> v[N];
int dfs(int x)
{
    vis[x] = 1;
    int s = 1;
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
    long long ans = -m;
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            long long s = dfs(i);
            ans += s * (s - 1) / 2;
        }
    cout << ans;
}
