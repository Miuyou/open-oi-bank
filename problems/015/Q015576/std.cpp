#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
using State = tuple<long long, int, int>;
int firstId[N], cnt[N];
long long ans[N];
vector<pair<int, int>> g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    priority_queue<State, vector<State>, greater<State>> q;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        if (c)
            q.push({0, i, c});
    }
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
    }
    while (!q.empty())
    {
        auto [t, u, c] = q.top();
        q.pop();
        if (cnt[u] == 2 || firstId[u] == c)
            continue;
        if (!cnt[u])
            firstId[u] = c;
        ++cnt[u];
        ans[u] += t;
        for (auto [v, w] : g[u])
            q.push({t + w, v, c});
    }
    for (int i = 1; i <= n; ++i)
        cout << (cnt[i] == 2 ? ans[i] : -1) << " ";
}
