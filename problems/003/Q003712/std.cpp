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
int need[N], p[N], at[N], a[N], b[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 1; j <= n; ++j)
        {
            if (s[j - 1] == '1')
                v[i].push_back(j);
        }
        at[i] = p[i] = i;
    }
    if (match(n) < n)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        need[mat[i]] = i;
    int t = 0;
    for (int i = 1; i <= n; ++i)
    {
        int j = at[need[i]];
        if (i == j)
            continue;
        a[++t] = i;
        b[t] = j;
        swap(p[i], p[j]);
        at[p[i]] = i;
        at[p[j]] = j;
    }
    cout << t << "\n";
    for (int i = 1; i <= t; ++i)
        cout << a[i] << " " << b[i] << "\n";
}
