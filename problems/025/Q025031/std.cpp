#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
vector<pair<int, int>> edge[N];
vector<int> g[N], block[N], bel[N], ask[N];
int u[N], v[N], ans[N], cnt[N];
bool vis[N], in[N];

void dfs(int x, vector<int> &a)
{
    vis[x] = true;
    a.push_back(x);
    for (int y : g[x])
        if (!vis[y])
            dfs(y, a);
}

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    int b = sqrt(m);
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c;
        cin >> x >> y >> c;
        edge[c].push_back({x, y});
    }
    for (int i = 1; i <= q; ++i)
    {
        cin >> u[i] >> v[i];
        ask[u[i]].push_back(i);
    }
    int tot = 0;
    for (int c = 1; c <= m; ++c)
    {
        vector<int> pt;
        for (auto [x, y] : edge[c])
        {
            if (g[x].empty())
                pt.push_back(x);
            if (g[y].empty())
                pt.push_back(y);
            g[x].push_back(y);
            g[y].push_back(x);
        }
        for (int x : pt)
            if (!vis[x])
            {
                vector<int> a;
                dfs(x, a);
                int s = a.size();
                if (s <= 2)
                    continue;
                if (s > b)
                {
                    for (int y : a)
                        in[y] = true;
                    for (int i = 1; i <= q; ++i)
                    {
                        if (in[u[i]] && in[v[i]])
                            ans[i] += s - 2;
                    }
                    for (int y : a)
                        in[y] = false;
                }
                else
                {
                    block[++tot] = a;
                    for (int y : a)
                        bel[y].push_back(tot);
                }
            }
        for (int x : pt)
        {
            g[x].clear();
            vis[x] = false;
        }
    }
    for (int x = 1; x <= n; ++x)
    {
        for (int j : bel[x])
        {
            int t = block[j].size() - 2;
            for (int y : block[j])
                cnt[y] += t;
        }
        for (int i : ask[x])
            ans[i] += cnt[v[i]];
        for (int j : bel[x])
            for (int y : block[j])
                cnt[y] = 0;
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
