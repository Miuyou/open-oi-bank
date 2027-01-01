#include <bits/stdc++.h>
using namespace std;
const int N = 310;
vector<int> v[N], seat[N];
int n, m, c[N], vis[N], tim;
bool dfs(int x, int t)
{
    for (int y : v[x])
    {
        if (vis[y] == tim)
            continue;
        vis[y] = tim;
        if ((int)seat[y].size() < c[y] + t)
        {
            seat[y].push_back(x);
            return true;
        }
        for (int &z : seat[y])
        {
            if (dfs(z, t))
            {
                z = x;
                return true;
            }
        }
    }
    return false;
}
bool check(int t)
{
    for (int i = 1; i <= m; ++i)
        seat[i].clear();
    for (int i = 1; i <= n; ++i)
    {
        ++tim;
        if (!dfs(i, t))
            return false;
    }
    return true;
}
int main()
{
    int k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> c[i];
    for (int i = 1; i <= k; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
    if (!check(n))
    {
        cout << -1;
        return 0;
    }
    int l = 0, r = n;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
