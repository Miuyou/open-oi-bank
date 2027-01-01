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

bool a[N], b[N], used[N];
void go(int x)
{
    a[x] = 1;
    for (int y : v[x])
        if (!b[y])
        {
            b[y] = 1;
            if (mat[y])
                go(mat[y]);
        }
}
int main()
{
    int k;
    cin >> n >> m >> k;
    while (k--)
    {
        int x, y;
        cin >> x >> y;
        v[y].push_back(x);
    }
    int ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        ++tot;
        if (dfs(i))
            ++ans;
    }
    for (int i = 1; i <= n; ++i)
        used[mat[i]] = 1;
    for (int i = 1; i <= m; ++i)
        if (!used[i])
            go(i);
    cout << ans << " " << count(b + 1, b + n + 1, true);
}
