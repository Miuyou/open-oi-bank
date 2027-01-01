#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

struct edge
{
    int y, t;
};
vector<edge> v[N];
int c[N], w[N];
long long s[2];
bool dfs(int x, int k)
{
    c[x] = k;
    s[k] += w[x];
    for (auto [y, t] : v[x])
    {
        if (c[y] < 0)
        {
            if (!dfs(y, k ^ t))
                return 0;
        }
        else if (c[y] != (k ^ t))
            return 0;
    }
    return 1;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y, t;
        cin >> x >> y >> t;
        v[x].push_back({y, t});
        v[y].push_back({x, t});
    }
    memset(c, -1, sizeof(c));
    long long ans = 0;
    int ways = 1;
    for (int i = 1; i <= n; ++i)
        if (c[i] < 0)
        {
            s[0] = s[1] = 0;
            if (!dfs(i, 0))
            {
                puts("-1");
                return 0;
            }
            ans += max(s[0], s[1]);
            if (s[0] == s[1])
                ways = ways * 2 % 998244353;
        }
    cout << ans << " " << ways;
}
