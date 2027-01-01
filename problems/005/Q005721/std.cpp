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

char a[55][55];
int b[55][55];
int main()
{
    cin >> n >> m;
    int r = 0, c = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            cin >> a[i][j];
            if (a[i][j] != '.')
                continue;
            if (a[i][j - 1] != '.')
                ++r;
            b[i][j] = r;
        }
    for (int j = 1; j <= m; ++j)
        for (int i = 1; i <= n; ++i)
        {
            if (a[i][j] != '.')
                continue;
            if (a[i - 1][j] != '.')
                ++c;
            v[b[i][j]].push_back(c);
        }
    int ans = 0;
    for (int i = 1; i <= r; ++i)
    {
        ++tot;
        if (dfs(i))
            ++ans;
    }
    cout << ans;
}
