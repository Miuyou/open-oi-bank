#include <bits/stdc++.h>
using namespace std;
const int N = 3010, inf = 1000000000;
struct edge
{
    int y, w;
};
vector<edge> e;
vector<int> v[N];
int s, t, d[N], cur[N];
void add(int x, int y, int w)
{
    v[x].push_back(e.size());
    e.push_back({y, w});
    v[y].push_back(e.size());
    e.push_back({x, 0});
}
bool bfs()
{
    memset(d, 0, sizeof d);
    memset(cur, 0, sizeof cur);
    queue<int> q;
    q.push(s);
    d[s] = 1;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int i : v[x])
        {
            int y = e[i].y;
            if (e[i].w && !d[y])
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
        }
    }
    return d[t] != 0;
}
int dfs(int x, int f)
{
    if (x == t)
        return f;
    int sum = 0;
    for (int &j = cur[x]; j < (int)v[x].size(); ++j)
    {
        int i = v[x][j], y = e[i].y;
        if (!e[i].w || d[y] != d[x] + 1)
            continue;
        int k = dfs(y, min(f - sum, e[i].w));
        e[i].w -= k;
        e[i ^ 1].w += k;
        sum += k;
        if (sum == f)
            break;
    }
    return sum;
}
int flow()
{
    int ans = 0;
    while (bfs())
        ans += dfs(s, inf);
    return ans;
}

int n, m;
void read()
{
    scanf("%d%d", &n, &m);
    s = 1;
    t = n;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        add(x, y, w);
    }
}

int dfn[N], low[N], st[N], top, tot, col[N], cnt;
void tarjan(int x)
{
    dfn[x] = low[x] = ++tot;
    st[++top] = x;
    for (int i : v[x])
        if (e[i].w)
        {
            int y = e[i].y;
            if (!dfn[y])
            {
                tarjan(y);
                low[x] = min(low[x], low[y]);
            }
            else if (!col[y])
                low[x] = min(low[x], dfn[y]);
        }
    if (low[x] == dfn[x])
    {
        ++cnt;
        int y;
        do
        {
            y = st[top--];
            col[y] = cnt;
        } while (y != x);
    }
}

int main()
{
    read();
    flow();
    for (int i = 1; i <= n; ++i)
        if (!dfn[i])
            tarjan(i);
    for (int i = 0; i < 2 * m; i += 2)
    {
        int a = col[e[i ^ 1].y], b = col[e[i].y];
        if (e[i].w || a == b)
            putchar('N');
        else if (a == col[s] && b == col[t])
            putchar('A');
        else
            putchar('S');
    }
}
