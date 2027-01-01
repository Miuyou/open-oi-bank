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

int l[N], r[N], p[N];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i] >> p[i];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (r[i] + abs(p[i] - p[j]) <= l[j])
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
