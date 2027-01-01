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
const int K = 100000 + 10;
char a[N], b[N];
int x[K], y[K], one[N], two[N];
bool used[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k >> (a + 1) >> (b + 1);
    for (int i = 1; i <= k; ++i)
    {
        scanf("%d%d", &x[i], &y[i]);
        one[x[i]] = two[y[i]] = i;
        if (a[x[i]] == '1' && b[y[i]] == '1')
            v[x[i]].push_back(y[i]);
    }
    match(n);
    vector<int> ans;
    for (int i = 1; i <= k; ++i)
    {
        if (mat[y[i]] == x[i] && !used[x[i]])
        {
            ans.push_back(i);
            used[x[i]] = true;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == '1' && !used[i])
            ans.push_back(one[i]);
    }
    for (int i = 1; i <= m; ++i)
    {
        if (b[i] == '1' && !mat[i])
            ans.push_back(two[i]);
    }
    for (int z : ans)
    {
        if (!z)
        {
            cout << -1;
            return 0;
        }
    }
    cout << ans.size();
    for (int z : ans)
        cout << " " << z;
}
