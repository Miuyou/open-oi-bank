#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
using State = tuple<long long, int, int>;
long long h[N], d[N];
int cnt[N];
vector<pair<int, long long>> g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w + h[u] - h[v]});
    }
    priority_queue<State, vector<State>, greater<State>> q;
    fill(d + 2, d + n + 1, inf);
    q.push({0, 0, 1});
    while (!q.empty())
    {
        auto [t, k, u] = q.top();
        q.pop();
        if (t != d[u] || k != cnt[u])
            continue;
        for (auto [v, w] : g[u])
        {
            if (make_pair(t + w, k + 1) < make_pair(d[v], cnt[v]))
            {
                d[v] = t + w;
                cnt[v] = k + 1;
                q.push({d[v], cnt[v], v});
            }
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] == inf)
            cout << "0 -1\n";
        else
            cout << d[i] + h[i] - h[1] << " " << cnt[i] << "\n";
    }
}
