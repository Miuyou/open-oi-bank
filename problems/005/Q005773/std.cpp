#include <bits/stdc++.h>
using namespace std;
const int N = 200010, p = 998244353;
vector<int> a[N];
long long f[N][2], g[N][2];
long long ways(int x)
{
    if (f[x][0] == f[x][1])
        return (g[x][0] + g[x][1]) % p;
    return g[x][f[x][0] > f[x][1]];
}
void dfs(int x, int fa)
{
    g[x][0] = g[x][1] = 1;
    for (int y : a[x])
        if (y != fa)
        {
            dfs(y, x);
            f[x][0] += f[y][1];
            g[x][0] = g[x][0] * g[y][1] % p;
            f[x][1] += min(f[y][0], f[y][1]);
            g[x][1] = g[x][1] * ways(y) % p;
        }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> f[i][1];
    for (int i = 1, x, y; i < n; ++i)
    {
        cin >> x >> y;
        a[x].push_back(y);
        a[y].push_back(x);
    }
    dfs(1, 0);
    cout << min(f[1][0], f[1][1]) << " " << ways(1);
}
