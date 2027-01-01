#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 61;
struct Event
{
    int t, op, u, id;
    bool operator<(const Event &b) const
    {
        return tie(t, op) < tie(b.t, b.op);
    }
};
long long a[N], f[N], cost[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    vector<Event> e;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, s, t;
        cin >> u >> v >> s >> t;
        e.push_back({s, 1, u, i});
        e.push_back({t, 0, v, i});
        cost[i] = inf;
    }
    sort(e.begin(), e.end());
    fill(f + 2, f + n + 1, inf);
    pair<long long, int> ans = {inf, 0};
    for (auto [t, op, u, i] : e)
    {
        if (op)
        {
            if (f[u] != inf && u != n)
                cost[i] = f[u] + a[u] * t;
        }
        else if (cost[i] != inf)
        {
            f[u] = min(f[u], cost[i] - a[u] * t);
            if (u == n)
                ans = min(ans, make_pair(cost[i], t));
        }
    }
    if (ans.first == inf)
        cout << "-1 -1";
    else
        cout << ans.first << " " << ans.second;
}
