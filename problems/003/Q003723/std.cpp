#include <bits/stdc++.h>
using namespace std;
const int N = 90;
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
const int M = 3210;
int x[M], y[M], ans[M];
vector<int> num[N][N];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n * d; ++i)
    {
        cin >> x[i] >> y[i];
        num[x[i]][y[i]].push_back(i);
    }
    for (int k = 1; k <= d; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            v[i].clear();
            mat[i] = 0;
        }
        for (int i = 1; i <= n * d; ++i)
        {
            if (!ans[i])
                v[x[i]].push_back(y[i]);
        }
        match(n);
        for (int j = 1; j <= n; ++j)
        {
            int i = mat[j];
            ans[num[i][j].back()] = k;
            num[i][j].pop_back();
        }
    }
    for (int i = 1; i <= n * d; ++i)
        cout << ans[i] << " ";
}
