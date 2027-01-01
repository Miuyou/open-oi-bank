#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const long long INF = 1LL << 60;
struct Edge
{
    int y, w;
};
vector<Edge> v[N];
long long d[N];
int a[N];
struct State
{
    long long w;
    int x;
    bool operator<(const State &b) const
    {
        return w > b.w;
    }
};
priority_queue<State> q;
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    fill(a + 1, a + n + 1, -1);
    fill(d + 1, d + n + 1, INF);
    for (int i = 1; i <= k; ++i)
    {
        int x, h;
        scanf("%d%d", &x, &h);
        a[x] = h;
        d[x] = h;
        q.push({h, x});
    }
    while (!q.empty())
    {
        auto [w, x] = q.top();
        q.pop();
        if (w != d[x])
            continue;
        for (auto [y, z] : v[x])
        {
            if (d[x] + z >= d[y])
                continue;
            d[y] = d[x] + z;
            q.push({d[y], y});
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] != -1 && a[i] != d[i])
        {
            cout << -1;
            return 0;
        }
        ans += d[i];
    }
    cout << ans;
}
