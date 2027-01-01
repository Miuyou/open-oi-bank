#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 300010;
int n, m;

struct edge
{
    int y, id;
};
vector<edge> v[N];
int dfn[N], low[N], tot;
bool cut[M];
void dfs(int x, int from)
{
    dfn[x] = low[x] = ++tot;
    for (auto [y, id] : v[x])
        if (id != from)
        {
            if (!dfn[y])
            {
                dfs(y, id);
                low[x] = min(low[x], low[y]);
                if (low[y] > dfn[x])
                    cut[id] = 1;
            }
            else
                low[x] = min(low[x], dfn[y]);
        }
}

int main()
{
    int s;
    cin >> n >> m >> s;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    int k = 0;
    for (int i = 1; i <= n; ++i)
        k += v[i].size() % 2;
    if (k && (k != 2 || v[s].size() % 2 == 0))
    {
        puts("0");
        return 0;
    }
    dfs(s, 0);
    int ans = 0;
    for (auto e : v[s])
        if (!cut[e.id] || v[s].size() == 1)
            ans++;
    cout << ans;
}
