#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 62;
struct edge
{
    int y, w;
};
struct node
{
    int x;
    long long d;
    bool operator<(const node &b) const
    {
        return d > b.d;
    }
};
int n, m;

long long d[N];
vector<edge> v[N];
void work(vector<edge> g[], int s, long long dis[])
{
    priority_queue<node> q;
    fill(dis + 1, dis + n + 1, inf);
    dis[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        auto [x, t] = q.top();
        q.pop();
        if (dis[x] != t)
            continue;
        for (auto [y, w] : g[x])
            if (t + w < dis[y])
            {
                dis[y] = t + w;
                q.push({y, dis[y]});
            }
    }
}

int p[20];
long long g[20][20], f[1 << 16][17];
int main()
{
    int k;
    cin >> n >> m >> k;
    p[0] = 1;
    p[k + 1] = n;
    for (int i = 1; i <= k; ++i)
        cin >> p[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
    }
    for (int i = 0; i <= k; ++i)
    {
        work(v, p[i], d);
        for (int j = 0; j <= k + 1; ++j)
            g[i][j] = d[p[j]];
    }
    int z = 1 << k;
    for (int i = 0; i < z; ++i)
        fill(f[i], f[i] + k + 1, inf);
    f[0][0] = 0;
    for (int i = 0; i < z; ++i)
        for (int x = 0; x <= k; ++x)
            if (f[i][x] != inf)
            {
                for (int y = 1; y <= k; ++y)
                    if (!(i >> (y - 1) & 1))
                    {
                        int j = i | (1 << (y - 1));
                        f[j][y] = min(f[j][y], f[i][x] + g[x][y]);
                    }
            }
    long long ans = inf;
    for (int i = 1; i <= k; ++i)
        if (f[z - 1][i] != inf)
            ans = min(ans, f[z - 1][i] + g[i][k + 1]);
    cout << (ans == inf ? -1 : ans);
}
