#include <bits/stdc++.h>
using namespace std;
const int N = 510;
vector<int> v[N];
int mat[N], vis[N], tim;
bool dfs(int x)
{
    for (int y : v[x])
    {
        if (vis[y] == tim)
            continue;
        vis[y] = tim;
        if (!mat[y] || dfs(mat[y]))
        {
            mat[y] = x;
            return true;
        }
    }
    return false;
}
int match(int n)
{
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++tim;
        if (dfs(i))
            ++ans;
    }
    return ans;
}
bool old[N][N];
int a[N], b[N];
int main()
{
    int n, k, p;
    cin >> n >> k >> p;
    for (int i = 1; i <= k; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        old[x][y] = true;
    }
    for (int i = 1; i <= p; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if ((a[x] && a[x] != y) || (b[y] && b[y] != x))
        {
            cout << -1;
            return 0;
        }
        a[x] = y;
        b[y] = x;
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i])
        {
            ans += old[i][a[i]];
            continue;
        }
        ans++;
        for (int j = 1; j <= n; ++j)
        {
            if (!b[j] && !old[i][j])
                v[i].push_back(j);
        }
    }
    cout << ans - match(n);
}
