#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
int d[N];
bool vis[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        d[x]++;
        d[y]--;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int dfs(int x)
{
    vis[x] = 1;
    int t = max(d[x], 0);
    for (int y : v[x])
        if (!vis[y])
            t += dfs(y);
    return t;
}
int main()
{
    cin >> n >> m;
    read();
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        if (!vis[i] && !v[i].empty())
            ans += max(1, dfs(i));
    cout << ans;
}
