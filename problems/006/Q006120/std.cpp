#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int p[N], cnt, m, mn[N];
void init()
{
    for (int i = 2; i <= m; ++i)
    {
        if (!mn[i])
        {
            mn[i] = p[++cnt] = i;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int t = p[j] * i;
            mn[t] = p[j];
            if (i % p[j] == 0)
                break;
        }
    }
}
int n, a[N], ans;
vector<pair<int, int>> e[N];
vector<int> v[N];
bool vis[N];
int dfs(int x, int fa)
{
    vis[x] = 1;
    int best = 0;
    for (int y : v[x])
        if (y != fa)
        {
            int t = dfs(y, x);
            ans = max(ans, best + t + 1);
            best = max(best, t);
        }
    return best + 1;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    init();
    ans = m > 1;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        int t = gcd(a[x], a[y]);
        while (t > 1)
        {
            int d = mn[t];
            e[d].push_back({x, y});
            while (t % d == 0)
                t /= d;
        }
    }
    for (int i = 1; i <= cnt; ++i)
    {
        auto &edges = e[p[i]];
        for (auto [x, y] : edges)
        {
            v[x].push_back(y);
            v[y].push_back(x);
        }
        for (auto [x, y] : edges)
            if (!vis[x])
                dfs(x, 0);
        for (auto [x, y] : edges)
        {
            v[x].clear();
            v[y].clear();
            vis[x] = vis[y] = 0;
        }
    }
    cout << ans;
}
