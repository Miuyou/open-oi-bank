#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int w[N];
bool done[N];
vector<pair<int, int>> g[N];
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        q.push({w[i], i});
    }
    for (int i = 1; i <= m; ++i)
    {
        int u, v, d;
        cin >> u >> v >> d;
        g[u].push_back({v, d});
    }
    for (int i = 1; i <= n; ++i)
    {
        while (done[q.top().second] || q.top().first != w[q.top().second])
            q.pop();
        int u = q.top().second;
        q.pop();
        done[u] = true;
        cout << u << (i == n ? '\n' : ' ');
        for (auto [v, d] : g[u])
        {
            if (done[v] || !w[v])
                continue;
            w[v] = max(0, w[v] - d);
            q.push({w[v], v});
        }
    }
}
