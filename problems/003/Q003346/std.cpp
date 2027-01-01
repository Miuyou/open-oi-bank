#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
vector<int> v[N];
long long f[N], g[N], h[N];
void dfs(int x, int fa)
{
    long long best = -inf;
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        f[x] += max(f[y], h[y]);
        g[x] += f[y];
        best = max(best, g[y] - f[y]);
    }
    h[x] = (best == -inf ? -inf : g[x] + best);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &g[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    cout << max(f[1], h[1]);
}
