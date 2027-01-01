#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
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

int st[N], top, ans[N];
void dfs(int x, int from)
{
    dfn[x] = low[x] = ++tot;
    st[++top] = x;
    for (auto [y, id] : v[x])
    {
        if (id == from)
            continue;
        if (!dfn[y])
        {
            dfs(y, id);
            low[x] = min(low[x], low[y]);
            if (low[y] >= dfn[x])
            {

                int p = top;
                while (st[p] != y)
                    --p;
                int k = top - p + 1;
                if (k >= 2)
                {
                    ans[x] += k;
                    for (int i = p; i <= top; ++i)
                        ans[st[i]] += k;
                }
                top = p - 1;
            }
        }
        else
            low[x] = min(low[x], dfn[y]);
    }
}

int main()
{
    cin >> n >> m;
    read();
    for (int i = 1; i <= n; ++i)
        if (!dfn[i])
        {
            top = 0;
            dfs(i, 0);
        }
    for (int i = 1; i <= n; ++i)
        printf("%d ", ans[i]);
}
