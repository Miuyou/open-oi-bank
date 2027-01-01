#include <bits/stdc++.h>
using namespace std;
int n, m, k, ans, x[2010], y[2010];
bool vis[510];
void dfs(int i, int c)
{
    if (c >= ans)
        return;
    while (i <= m && (vis[x[i]] || vis[y[i]]))
        ++i;
    if (i > m)
    {
        ans = c;
        return;
    }
    if (c == k)
        return;
    vis[x[i]] = 1;
    dfs(i + 1, c + 1);
    vis[x[i]] = 0;
    vis[y[i]] = 1;
    dfs(i + 1, c + 1);
    vis[y[i]] = 0;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> x[i] >> y[i];
    ans = k + 1;
    dfs(1, 0);
    cout << (ans > k ? -1 : ans);
}
