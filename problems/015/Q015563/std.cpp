#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
using State = tuple<long long, int, int, int>;
vector<pair<int, int>> g[N], h[N];
long long d[N][6][2];
priority_queue<State, vector<State>, greater<State>> q;
void relax(int x, int i, int b, long long t)
{
    if (t >= d[x][i][b])
        return;
    d[x][i][b] = t;
    q.push({t, x, i, b});
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        h[v].push_back({u, w});
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j <= k; ++j)
            d[i][j][0] = d[i][j][1] = inf;
    }
    relax(1, 0, 0, 0);
    while (!q.empty())
    {
        auto [t, u, i, b] = q.top();
        q.pop();
        if (t != d[u][i][b])
            continue;
        for (auto [v, w] : g[u])
            relax(v, i, 1, t + w);
        if (b && i < k)
        {
            for (auto [v, w] : h[u])
                relax(v, i + 1, 0, t + w);
        }
    }
    pair<long long, int> ans = {inf, 0};
    for (int i = 0; i <= k; ++i)
    {
        for (int b = 0; b < 2; ++b)
            ans = min(ans, make_pair(d[n][i][b], i));
    }
    if (ans.first == inf)
        cout << "-1 -1";
    else
        cout << ans.first << " " << ans.second;
}
