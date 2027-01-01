#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, dfn[N], low[N], s[N], tot;
long long ans[N];
vector<int> v[N];
void dfs(int x, int fa)
{
    dfn[x] = low[x] = ++tot;
    s[x] = 1;
    int rem = n - 1;
    for (int y : v[x])
        if (y != fa)
        {
            if (!dfn[y])
            {
                dfs(y, x);
                s[x] += s[y];
                low[x] = min(low[x], low[y]);
                if (low[y] >= dfn[x])
                {
                    rem -= s[y];
                    ans[x] += 1LL * s[y] * rem;
                }
            }
            else
                low[x] = min(low[x], dfn[y]);
        }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%lld\n", ans[i]);
}
