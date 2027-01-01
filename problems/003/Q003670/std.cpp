#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int mod = 1000000007;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int l[N], r[N];
long long d[N];
bool vis[N];
long long count_ways(int s)
{
    queue<int> q;
    q.push(s);
    vis[s] = true;
    long long L = l[s], R = r[s];
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        L = max(L, l[x] - d[x]);
        R = min(R, r[x] - d[x]);
        for (auto e : v[x])
        {
            int y = e.y;
            if (vis[y])
            {
                if (d[y] != d[x] + e.w)
                    return 0;
                continue;
            }
            d[y] = d[x] + e.w;
            vis[y] = true;
            q.push(y);
        }
    }
    return max(0LL, R - L + 1);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &l[i], &r[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, -w});
    }
    long long ans = 1;
    for (int i = 1; i <= n && ans; ++i)
    {
        if (!vis[i])
            ans = ans * count_ways(i) % mod;
    }
    cout << ans;
}
