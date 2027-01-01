#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, d[N][4];
vector<pair<int, int>> g[N];
int solve(int s)
{
    memset(d, -1, sizeof(d));
    queue<pair<int, int>> q;
    for (auto [v, c] : g[1])
    {
        if (c == s && d[v][c] < 0)
        {
            d[v][c] = 1;
            q.push({v, c});
        }
    }
    while (!q.empty())
    {
        auto [u, c] = q.front();
        q.pop();
        for (auto [v, t] : g[u])
        {
            if (t == c || d[v][t] >= 0)
                continue;
            d[v][t] = d[u][c] + 1;
            q.push({v, t});
        }
    }
    int ans = m + 1;
    for (int c = 1; c <= 3; ++c)
        if (c != s && d[1][c] >= 0)
            ans = min(ans, d[1][c]);
    return ans;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, c;
        cin >> u >> v >> c;
        g[u].push_back({v, c});
    }
    int ans = min({solve(1), solve(2), solve(3)});
    cout << (ans > m ? -1 : ans) << "\n";
}
