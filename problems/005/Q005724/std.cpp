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

bool f[410][410];
int main()
{
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        f[x][y] = 1;
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            if (f[i][k])
                for (int j = 1; j <= n; ++j)
                    f[i][j] |= f[k][j];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (f[i][j])
                v[i].push_back(j);
    int ans = n;
    for (int i = 1; i <= n; ++i)
    {
        ++tot;
        if (dfs(i))
            --ans;
    }
    cout << ans;
}
