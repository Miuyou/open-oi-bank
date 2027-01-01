#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 300010;
struct edge
{
    int v, w, id;
};
vector<edge> e[N];
int dfn[N], low[N], tim, c[N];
bool bridge[M];
void dfs(int u, int pe)
{
    low[u] = dfn[u] = ++tim;
    for (auto [v, w, id] : e[u])
    {
        if (id == pe)
            continue;
        if (!dfn[v])
        {
            dfs(v, id);
            low[u] = min(low[u], low[v]);
            if (low[v] > dfn[u])
                bridge[id] = true;
        }
        else
            low[u] = min(low[u], dfn[v]);
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w, i});
        e[v].push_back({u, w, i});
    }
    for (int i = 1; i <= n; ++i)
        if (!dfn[i])
            dfs(i, 0);
    fill(c + 1, c + n + 1, -1);
    long long even = 0, odd = 0, both = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (c[i] != -1)
            continue;
        queue<int> q;
        q.push(i);
        c[i] = 0;
        long long cnt[2] = {};
        bool ok = true;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            ++cnt[c[u]];
            for (auto [v, w, id] : e[u])
            {
                if (bridge[id])
                    continue;
                if (c[v] == -1)
                {
                    c[v] = c[u] ^ w;
                    q.push(v);
                }
                else if ((c[u] ^ c[v]) != w)
                    ok = false;
            }
        }
        long long a = cnt[0], b = cnt[1];
        if (ok)
        {
            even += a * (a - 1) / 2 + b * (b - 1) / 2;
            odd += a * b;
        }
        else
            both += (a + b) * (a + b - 1) / 2;
    }
    cout << even << " " << odd << " " << both;
}
