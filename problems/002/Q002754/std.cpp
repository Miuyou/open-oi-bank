#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], g[N];
bool vis[N];
void dfs(int x, vector<int> a[])
{
    vis[x] = 1;
    for (auto y : a[x])
        if (!vis[y])
            dfs(y, a);
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        g[y].push_back(x);
    }
    dfs(1, v);
    for (int i = 2; i <= n; ++i)
    {
        if (!vis[i])
        {
            cout << 1 << " " << i;
            return 0;
        }
    }
    fill(vis + 1, vis + n + 1, 0);
    dfs(1, g);
    for (int i = 2; i <= n; ++i)
    {
        if (!vis[i])
        {
            cout << i << " " << 1;
            return 0;
        }
    }
    cout << "0 0";
}
