#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 1000000007;
const long long inf = 1LL << 60;
struct edge
{
    int y, t, w;
};
struct node
{
    long long d;
    int x;
    bool operator<(const node &u) const
    {
        return d > u.d;
    }
};
vector<edge> v[N];
priority_queue<node> q;
long long d[N], f[31][N];
int g[31][N], id[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    while (m--)
    {
        int x, y, t, w;
        cin >> x >> y >> t >> w;
        v[x].push_back({y, t, w});
    }
    fill(d + 2, d + n + 1, inf);
    q.push({0, 1});
    int tot = 0;
    while (!q.empty())
    {
        auto u = q.top();
        q.pop();
        int x = u.x;
        if (u.d != d[x])
            continue;
        id[++tot] = x;
        for (auto e : v[x])
            if (d[x] + e.t < d[e.y])
            {
                d[e.y] = d[x] + e.t;
                q.push({d[e.y], e.y});
            }
    }
    if (d[n] == inf)
    {
        cout << "NONE";
        return 0;
    }
    for (int i = 0; i <= k; ++i)
        fill(f[i] + 1, f[i] + n + 1, -inf);
    f[0][1] = 0;
    g[0][1] = 1;
    long long ans = -inf;
    int cnt = 0;
    for (int i = 0; i <= k; ++i)
    {
        for (int j = 1; j <= tot; ++j)
        {
            int x = id[j];
            if (f[i][x] == -inf)
                continue;
            for (auto e : v[x])
            {
                int y = e.y;
                long long t = i + d[x] + e.t - d[y];
                if (t > k)
                    continue;
                long long w = f[i][x] + e.w;
                if (w > f[t][y])
                    f[t][y] = w, g[t][y] = g[i][x];
                else if (w == f[t][y])
                    g[t][y] = (g[t][y] + g[i][x]) % mod;
            }
        }
        if (f[i][n] > ans)
            ans = f[i][n], cnt = g[i][n];
        else if (f[i][n] == ans)
            cnt = (cnt + g[i][n]) % mod;
    }
    cout << ans << " " << cnt;
}
