#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, a[N], b[N], w[N], state[N];
vector<pair<int, int>> g[N];
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
void init()
{
    while (!q.empty())
        q.pop();
    for (int i = 1; i <= n; ++i)
    {
        state[i] = 0;
        w[i] = a[i];
        q.push({w[i], i});
    }
}
void finish(int u)
{
    state[u] = 2;
    for (auto [v, d] : g[u])
    {
        if (state[v] || !w[v])
            continue;
        w[v] = max(0, w[v] - d);
        q.push({w[v], v});
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= m; ++i)
    {
        int u, v, d;
        cin >> u >> v >> d;
        g[u].push_back({v, d});
    }
    init();
    long long x = 0, s = 0;
    while (!q.empty())
    {
        auto [v, u] = q.top();
        q.pop();
        if (state[u] || w[u] != v)
            continue;
        x = max(x, v - s);
        s += b[u];
        finish(u);
    }
    cout << x << "\n";
    init();
    priority_queue<int, vector<int>, greater<int>> ready;
    for (int i = 1; i <= n; ++i)
    {
        while (!q.empty() && q.top().first <= x)
        {
            auto [v, u] = q.top();
            q.pop();
            if (state[u] || w[u] != v)
                continue;
            state[u] = 1;
            ready.push(u);
        }
        int u = ready.top();
        ready.pop();
        cout << u << (i == n ? '\n' : ' ');
        x += b[u];
        finish(u);
    }
}
