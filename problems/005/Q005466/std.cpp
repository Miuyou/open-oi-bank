#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
struct edge
{
    int y, w;
};
vector<edge> v[N];

long long a[N], b[N], c[N];
int dfs(int x, int f, long long d[])
{
    int z = x;
    for (auto e : v[x])
        if (e.y != f)
        {
            d[e.y] = d[x] + e.w;
            int y = dfs(e.y, x, d);
            if (d[y] > d[z])
                z = y;
        }
    return z;
}

int main()
{
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    int u = dfs(1, 0, c), w = dfs(u, 0, a);
    dfs(w, 0, b);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        if (i != u && i != w)
            ans = max(ans, (a[i] + b[i] + a[w]) / 2);
    cout << ans;
}
