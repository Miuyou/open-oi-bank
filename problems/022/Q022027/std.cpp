#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int t[N], r[N], b[N];
priority_queue<int> heap[N];
int top(int u, int x)
{
    auto &s = heap[u];
    while (!s.empty() && r[s.top()] < x)
        s.pop();
    return s.empty() ? 0 : s.top();
}
vector<int> startAt[N];
vector<pair<int, int>> ask[N];
int ans[N];
int main()
{
    int g, m, n, q;
    cin >> g >> m >> n >> q;
    b[0] = 64;
    for (int i = 1; i <= n; ++i)
    {
        int l;
        cin >> t[i] >> l >> r[i] >> b[i];
        startAt[l].push_back(i);
    }
    for (int i = 1; i <= q; ++i)
    {
        int u, x;
        cin >> u >> x;
        ask[x].push_back({u, i});
    }
    for (int x = 1; x <= m; ++x)
    {
        for (int i : startAt[x])
            heap[t[i]].push(i);
        for (auto [u, i] : ask[x])
        {
            ans[i] = top(u, x);
            if (!ans[i])
                ans[i] = top(0, x);
        }
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << " " << b[ans[i]] << "\n";
}
