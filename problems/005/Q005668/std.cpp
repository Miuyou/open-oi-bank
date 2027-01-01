#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, dfn[N], low[N], tot, st[N], top, c[N], cnt;
vector<int> v[N];
void dfs(int x)
{
    dfn[x] = low[x] = ++tot;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!c[y])
            low[x] = min(low[x], dfn[y]);
    }
    if (low[x] != dfn[x])
        return;
    ++cnt;
    while (1)
    {
        int y = st[top--];
        c[y] = cnt;
        if (y == x)
            break;
    }
}
void build()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
    }
    for (int i = 1; i <= n; ++i)
        if (!dfn[i])
            dfs(i);
}

bool out[N];
int main()
{
    cin >> n >> m;
    build();
    for (int x = 1; x <= n; ++x)
        for (int y : v[x])
            if (c[x] != c[y])
                out[c[x]] = 1;
    int p = 0;
    for (int i = 1; i <= cnt; ++i)
        if (!out[i])
        {
            if (p)
            {
                cout << "0 0";
                return 0;
            }
            p = i;
        }
    int num = 0, id = 0;
    for (int i = 1; i <= n; ++i)
        if (c[i] == p)
        {
            ++num;
            if (!id)
                id = i;
        }
    cout << num << " " << id;
}
