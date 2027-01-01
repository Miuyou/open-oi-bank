#include <bits/stdc++.h>
using namespace std;
const int N = 200010, inf = 1000000000;
int a[N], d[N];
vector<pair<int, int>> g[N];
priority_queue<pair<int, int>> q;
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        int w = max(1, (a[y] - a[x] + 19) / 20);
        g[y].push_back({x, w});
    }
    for (int i = 1; i <= n; ++i)
    {
        d[i] = inf;
        if (a[i] < a[s])
        {
            d[i] = 0;
            q.push({0, i});
        }
    }
    while (!q.empty())
    {
        auto [v, x] = q.top();
        q.pop();
        if (-v != d[x])
            continue;
        if (x == s)
        {
            cout << d[x];
            return 0;
        }
        for (auto [y, w] : g[x])
        {
            int t = max(d[x] + 1, w);
            if (t < d[y])
            {
                d[y] = t;
                q.push({-t, y});
            }
        }
    }
    cout << -1;
}
