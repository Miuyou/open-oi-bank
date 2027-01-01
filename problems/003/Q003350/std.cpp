#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
vector<int> v[N];
int f[N], g[N];
void dfs(int x, int fa)
{
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        int t = (f[y] + g[y]) % mod;
        g[x] = (1LL * g[x] * t + 1LL * f[x] * g[y]) % mod;
        f[x] = 1LL * f[x] * t % mod;
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &g[i]);
        f[i] = 1 - g[i];
    }
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    cout << g[1];
}
