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

int a[185][185], k;
bool check(int w)
{
    fill(mat + 1, mat + m + 1, 0);
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        v[i].clear();
        for (int j = 1; j <= m; ++j)
            if (a[i][j] >= w)
                v[i].push_back(j);
        ++tot;
        if (dfs(i) && ++cnt == k)
            return true;
    }
    return false;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    int l = 0, r = 1000000000;
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
