#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[N], sz[N], id[N], a, b, ans, cnt;
vector<pair<int, int>> e[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
bool dfs(int u, int fa)
{
    if (u == b)
        return true;
    for (auto [v, w] : e[u])
    {
        if (v == fa)
            continue;
        if (dfs(v, u))
        {
            ++cnt;
            ans = min(ans, w);
            return true;
        }
    }
    return false;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 0; i <= n; ++i)
    {
        f[i] = id[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= k; ++i)
    {
        int x;
        cin >> x;
        id[x] = 0;
    }
    for (int i = 1; i <= n - k + 1; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        u = id[u];
        v = id[v];
        int x = find(u), y = find(v);
        if (x == y)
        {
            ++cnt;
            a = u;
            b = v;
            ans = w;
        }
        else
        {
            if (sz[x] < sz[y])
                swap(x, y);
            f[y] = x;
            sz[x] += sz[y];
            e[u].push_back({v, w});
            e[v].push_back({u, w});
        }
    }
    if (cnt != 1)
    {
        cout << "0 -1";
        return 0;
    }
    dfs(a, -1);
    cout << cnt << " " << ans;
}
