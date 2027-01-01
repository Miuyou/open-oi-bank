#include <bits/stdc++.h>
using namespace std;
const int N = 310;
const int mod = 1000000007;
vector<int> v[N];
int f[N][N], g[N][N], k;
void dfs(int x, int fa)
{
    f[x][0] = 1;
    if (k)
        g[x][1] = 1;
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        for (int j = k; j >= 0; --j)
        {
            int a = 0, b = 0;
            for (int t = 0; t <= j; ++t)
            {
                a = (a + 1LL * f[x][j - t] * (f[y][t] + g[y][t])) % mod;
                b = (b + 1LL * g[x][j - t] * f[y][t]) % mod;
            }
            f[x][j] = a;
            g[x][j] = b;
        }
    }
}
int main()
{
    int n;
    cin >> n >> k;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    cout << (f[1][k] + g[1][k]) % mod;
}
