#include <bits/stdc++.h>
using namespace std;

const int N = 50010, M = 110;
int n, m, s, t, q, limit[M], fail[N];
int cur, added[M], reused[M];
vector<pair<int, int>> g[N];
vector<int> path;

bool dfs(int u, int r)
{
    if (u == t)
        return true;
    if (fail[u] >= r)
    {
        ++reused[cur];
        return false;
    }
    if (r > 0)
    {
        for (auto [v, id] : g[u])
        {
            path.push_back(id);
            if (dfs(v, r - 1))
                return true;
            path.pop_back();
        }
    }
    fail[u] = r;
    ++added[cur];
    return false;
}

int main()
{
    cin >> n >> m >> s >> t >> q;
    for (int i = 1; i <= q; ++i)
        cin >> limit[i];
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back({v, i});
    }
    fill(fail + 1, fail + n + 1, -1);
    bool found = false;
    for (int i = 1; i <= q; ++i)
    {
        cur = i;
        if (dfs(s, limit[i]))
        {
            found = true;
            break;
        }
    }
    cout << cur << '\n';
    for (int i = 1; i <= cur; ++i)
        cout << added[i] << ' ' << reused[i] << '\n';
    if (!found)
        cout << -1 << '\n';
    else
    {
        cout << path.size();
        for (int id : path)
            cout << ' ' << id;
        cout << '\n';
    }
    return 0;
}
