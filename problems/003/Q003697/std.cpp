#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Edge
{
    int y, num;
};
vector<Edge> v[N];
int dfn[N], low[N], id[N], st[N];
int tim, top, cnt;
void dfs(int x)
{
    dfn[x] = low[x] = ++tim;
    st[++top] = x;
    for (auto e : v[x])
    {
        int y = e.y;
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!id[y])
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
    if (dfn[x] != low[x])
        return;
    cnt++;
    while (true)
    {
        int y = st[top--];
        id[y] = cnt;
        if (y == x)
            break;
    }
}
int pre[N], num[N];
int code(int x)
{
    return 2 * abs(x) + (x > 0);
}
void print(int s, int t)
{
    memset(pre, 0, sizeof pre);
    queue<int> q;
    q.push(s);
    pre[s] = s;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (auto [y, i] : v[x])
        {
            if (pre[y])
                continue;
            pre[y] = x;
            num[y] = i;
            q.push(y);
        }
    }
    vector<int> ans;
    for (int i = t; i != s; i = pre[i])
        ans.push_back(num[i]);
    reverse(ans.begin(), ans.end());
    cout << ans.size();
    for (int x : ans)
        cout << " " << x;
    cout << "\n";
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[code(x)].push_back({code(-y), i});
        v[code(y)].push_back({code(-x), i});
    }
    for (int i = 2; i <= 2 * n + 1; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (id[code(i)] != id[code(-i)])
            continue;
        cout << i << "\n";
        print(code(i), code(-i));
        print(code(-i), code(i));
        return 0;
    }
    cout << "OK";
}
