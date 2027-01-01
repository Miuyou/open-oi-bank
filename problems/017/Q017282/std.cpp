#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
int c[N], a[N], ban;
long long f[N][3], ans = -inf;
struct edge
{
    int y, id;
};
vector<edge> v[N];
void dfs(int x, int p)
{
    f[x][1] = f[x][2] = -inf;
    if (c[x])
        f[x][c[x]] = a[x];
    for (auto e : v[x])
    {
        int y = e.y;
        if (y == p || e.id == ban)
            continue;
        dfs(y, x);
        for (int j = 1; j <= 2; ++j)
        {
            if (f[x][3 - j] != -inf && f[y][j] != -inf)
                ans = max(ans, f[x][3 - j] + f[y][j]);
        }
        for (int j = 1; j <= 2; ++j)
        {
            if (f[y][j] != -inf)
                f[x][j] = max(f[x][j], a[x] + f[y][j]);
        }
    }
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (i <= k)
            p = i % k + 1;
        v[i].push_back({p, i});
        v[p].push_back({i, i});
    }
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (ban = 1; ban <= k; ++ban)
        dfs(1, 0);
    if (ans == -inf)
        cout << "NONE";
    else
        cout << ans;
}
