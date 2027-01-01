#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
map<int, int> row, col;
vector<int> v[N];
bool vis[N];
int ans[N], cnt;
void add(int x, int y)
{
    v[x].push_back(y);
    v[y].push_back(x);
}
void dfs(int x, int fa)
{
    vis[x] = 1;
    for (auto y : v[x])
        if (!vis[y])
            dfs(y, x);
    if (fa)
        ans[++cnt] = x;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        cin >> x >> y;
        if (!row[x])
            row[x] = i;
        else
            add(i, row[x]);
        if (!col[y])
            col[y] = i;
        else
            add(i, col[y]);
    }
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
            dfs(i, 0);
    printf("%d\n", cnt);
    for (int i = 1; i <= cnt; ++i)
        printf("%d%c", ans[i], i == cnt ? '\n' : ' ');
}
