#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int n, a[N];
long long c[30][2];
struct edge
{
    int y, w;
};
vector<edge> v[N];
void dfs(int x, int p, int z)
{
    for (int i = 0; i < 30; ++i)
        c[i][z >> i & 1] += a[x];
    for (auto [y, w] : v[x])
        if (y != p)
            dfs(y, x, z ^ w);
}
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dfs(1, 0, 0);
    long long ans = 0;
    for (int i = 29; i >= 0; --i)
        ans = (2 * ans + c[i][0] % mod * (c[i][1] % mod)) % mod;
    cout << ans;
}
