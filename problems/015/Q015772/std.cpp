#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
int l[N], r[N];
long long f[N][2];
vector<pair<int, int>> g[N];
void dfs(int u, int fa)
{
    f[u][0] = f[u][1] = inf;
    long long sum = 0;
    int h = 0;
    vector<long long> a;
    for (auto [v, w] : g[u])
    {
        if (v == fa)
            continue;
        dfs(v, u);
        long long x = f[v][0], y = f[v][1] + w;
        if (x == inf)
        {
            if (y >= inf)
                return;
            ++h;
            sum += y;
        }
        else
        {
            sum += x;
            if (y < inf)
                a.push_back(y - x);
        }
    }
    sort(a.begin(), a.end());
    for (int k = 0; k <= int(a.size()); ++k)
    {
        if (k)
            sum += a[k - 1];
        for (int p = 0; p < 2; ++p)
        {
            int d = k + h + p;
            if (l[u] <= d && d <= r[u])
                f[u][p] = min(f[u][p], sum);
        }
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    for (int i = 1; i < n; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    dfs(1, 0);
    cout << (f[1][0] == inf ? -1 : f[1][0]);
}
