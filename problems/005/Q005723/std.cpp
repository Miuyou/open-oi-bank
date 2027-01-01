#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
int n, m, tot, vis[N], mat[N];
vector<int> v[N];
bool dfs(int x)
{
    for (int y : v[x])
    {
        if (vis[y] == tot)
            continue;
        vis[y] = tot;
        if (!mat[y] || dfs(mat[y]))
        {
            mat[y] = x;
            return true;
        }
    }
    return false;
}

int k;
void read()
{
    scanf("%d%d%d", &n, &m, &k);
    while (k--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
}
int solve()
{
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++tot;
        if (dfs(i))
            ++ans;
    }
    return ans;
}

bool ok[N];
int main()
{
    read();
    for (int i = 1; i <= n; ++i)
    {
        if (v[i].empty())
        {
            cout << -1;
            return 0;
        }
        for (int y : v[i])
            ok[y] = 1;
    }
    for (int i = 1; i <= m; ++i)
        if (!ok[i])
        {
            cout << -1;
            return 0;
        }
    cout << n + m - solve();
}
