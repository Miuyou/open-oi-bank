#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, mod = 1000000007;
vector<int> v[N];
bool vis[N], ring;
int dfs(int x)
{
    int s = 1;
    vis[x] = true;
    if (v[x].size() != 2)
        ring = false;
    for (int y : v[x])
    {
        if (!vis[y])
            s += dfs(y);
    }
    return s;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int cnt = 0;
    long long ways = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        ring = true;
        int s = dfs(i);
        cnt += s / 2;
        if (ring)
            ways = ways * (s % 2 ? s : 2) % mod;
        else if (s % 2)
            ways = ways * ((s + 1) / 2) % mod;
    }
    cout << cnt << " " << ways;
}
