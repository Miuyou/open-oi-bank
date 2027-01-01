#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 300010;
int n, m, dfn[N], low[N], tot;
struct edge
{
    int y, id;
};
vector<edge> v[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
}

long long s[N], ans[M], sum;
void dfs(int x, int from)
{
    dfn[x] = low[x] = ++tot;
    for (auto [y, id] : v[x])
        if (id != from)
        {
            if (!dfn[y])
            {
                dfs(y, id);
                s[x] += s[y];
                low[x] = min(low[x], low[y]);
                if (low[y] > dfn[x])
                    ans[id] = s[y] * (sum - s[y]);
            }
            else
                low[x] = min(low[x], dfn[y]);
        }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        sum += s[i];
    }
    read();
    dfs(1, 0);
    for (int i = 1; i <= m; ++i)
        printf("%lld\n", ans[i]);
}
