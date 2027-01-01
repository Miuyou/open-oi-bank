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
int a[N];
bool bad[200010];
int main()
{
    int n, lim = 0, ones = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        lim = max(lim, 2 * a[i]);
        if (a[i] == 1)
            ones++;
    }
    for (int i = 2; i * i <= lim; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= lim; j += i)
            bad[j] = true;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] % 2 == 0)
            continue;
        for (int j = 1; j <= n; ++j)
        {
            if (a[j] % 2 == 0 && !bad[a[i] + a[j]])
                v[i].push_back(j);
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] <= 1 || a[i] % 2 == 0)
            continue;
        ++tim;
        if (dfs(i))
            ans++;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] != 1)
            continue;
        ++tim;
        if (dfs(i))
        {
            ans++;
            ones--;
        }
    }
    cout << ans + ones / 2;
}
