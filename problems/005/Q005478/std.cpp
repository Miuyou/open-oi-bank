#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
struct edge
{
    int y, w;
};
vector<edge> v[N];

const long long inf = 1LL << 60;
const int mod = 998244353;
int a[N];
long long f[N][2], g[N][2];
void relax(int x, int i, long long z, long long c)
{
    if (z < f[x][i])
    {
        f[x][i] = z;
        g[x][i] = 0;
    }
    if (z == f[x][i])
        g[x][i] = (g[x][i] + c) % mod;
}
void dfs(int x, int p)
{
    f[x][a[x] ^ 1] = inf;
    g[x][a[x]] = 1;
    for (auto e : v[x])
        if (e.y != p)
        {
            int y = e.y;
            dfs(y, x);
            long long d[2] = {f[x][0], f[x][1]}, c[2] = {g[x][0], g[x][1]};
            f[x][0] = f[x][1] = inf;
            g[x][0] = g[x][1] = 0;
            for (int i = 0; i <= 1; ++i)
                for (int j = 0; j <= 1; ++j)
                {
                    if (d[i] == inf || f[y][j] == inf)
                        continue;
                    long long z = d[i] + f[y][j], w = c[i] * g[y][j];
                    if (i + j <= 1)
                        relax(x, i + j, z, w);
                    if (j)
                        relax(x, i, z + e.w, w);
                }
        }
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dfs(1, 0);
    if (f[1][1] == inf)
        cout << "-1 0";
    else
        cout << f[1][1] << ' ' << g[1][1];
}
