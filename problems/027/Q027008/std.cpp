#include <bits/stdc++.h>
using namespace std;
const int N = 250 + 5;
struct edge
{
    int x, y, w, t;
};
edge e[4010];
vector<int> g[2][N];
bool vis[2][N];
long long d[N], f[N], c[4010];
int n, m, k;

void dfs(int x, int t)
{
    vis[t][x] = 1;
    for (int y : g[t][x])
        if (!vis[t][y])
            dfs(y, t);
}

bool check(long long p)
{
    for (int i = 1; i <= k; ++i)
        c[i] = (n + 1) * (e[i].w - p * e[i].t) + 1;
    fill(d + 1, d + n + 1, 0);
    for (int i = 1; i <= n; ++i)
    {
        copy(d + 1, d + n + 1, f + 1);
        bool flag = 0;
        for (int j = 1; j <= k; ++j)
        {
            int x = e[j].x, y = e[j].y;
            if (f[y] < d[x] + c[j])
            {
                f[y] = d[x] + c[j];
                flag = 1;
            }
        }
        if (!flag)
            return false;
        copy(f + 1, f + n + 1, d + 1);
    }
    return true;
}

int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        auto &[x, y, w, t] = e[i];
        cin >> x >> y >> w >> t;
        g[0][x].push_back(y);
        g[1][y].push_back(x);
    }
    dfs(1, 0);
    dfs(n, 1);
    for (int i = 1; i <= m; ++i)
    {
        if (vis[0][e[i].x] && vis[1][e[i].y])
            e[++k] = e[i];
    }
    int l = -1000000, r = 1000001;
    if (!check(l))
    {
        cout << "NONE";
        return 0;
    }
    while (r - l > 1)
    {
        int mid = l + (r - l) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid;
    }
    cout << l;
}
