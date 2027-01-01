#include <bits/stdc++.h>
using namespace std;
const int N = 610;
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
int p[N];
bool used[N], take[N];
void mark(int x)
{
    take[x] = true;
    for (int y : v[x])
    {
        if (!take[mat[y]])
            mark(mat[y]);
    }
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int c;
        cin >> c;
        p[i] = p[i - 1] + c;
    }
    for (int i = 1; i <= k; ++i)
    {
        int x, y;
        cin >> x >> y;
        for (int j = p[y - 1] + 1; j <= p[y]; ++j)
            v[x].push_back(j);
    }
    cout << n - match(n) << "\n";
    for (int i = 1; i <= p[m]; ++i)
        used[mat[i]] = true;
    for (int i = 1; i <= n; ++i)
    {
        if (!used[i])
            mark(i);
    }
    for (int i = 1; i <= n; ++i)
        cout << take[i];
}
