#include <bits/stdc++.h>
using namespace std;
const int N = 15;
int n, ans, tot, p[N][N], q[N][N];
bool col[N], used[N * N * 2];
string a[N];
void dfs(int i)
{
    if (i > n)
    {
        ans++;
        return;
    }
    for (int j = 1; j <= n; ++j)
    {
        int u = p[i][j], v = q[i][j];
        if (a[i][j] != '.' || col[j] || used[u] || used[v])
            continue;
        col[j] = used[u] = used[v] = true;
        dfs(i + 1);
        col[j] = used[u] = used[v] = false;
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] = " " + a[i];
        for (int j = 1; j <= n; ++j)
        {
            if (a[i][j] == '#')
                continue;
            p[i][j] = p[i - 1][j - 1];
            q[i][j] = q[i - 1][j + 1];
            if (!p[i][j])
                p[i][j] = ++tot;
            if (!q[i][j])
                q[i][j] = ++tot;
        }
    }
    dfs(1);
    cout << ans;
}
