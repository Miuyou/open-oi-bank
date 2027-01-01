#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, mod = 1000000007;
vector<int> v[N];
bool vis[N], ring;
int cnt;
void dfs(int x)
{
    vis[x] = true;
    ++cnt;
    if (v[x].size() < 2)
        ring = false;
    for (int y : v[x])
    {
        if (!vis[y])
            dfs(y);
    }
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
    int ans = 0;
    long long ways = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        cnt = 0;
        ring = true;
        dfs(i);
        if (ring)
        {
            ans += (cnt + 1) / 2;
            ways = ways * (cnt % 2 ? cnt : 2) % mod;
        }
        else
        {
            ans += cnt / 2;
            if (cnt % 2 == 0)
                ways = ways * (cnt / 2 + 1) % mod;
        }
    }
    cout << ans << " " << ways;
}
