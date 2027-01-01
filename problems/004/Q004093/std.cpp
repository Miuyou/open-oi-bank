#include <bits/stdc++.h>
using namespace std;
const int N = 310;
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
int a[N], b[N], to[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    bool ok = true;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            int w;
            scanf("%d", &w);
            if (w > a[i] + b[j])
                ok = false;
            if (w == a[i] + b[j])
                v[i].push_back(j);
        }
    }
    if (!ok)
        cout << "INVALID";
    else if (match(n) < n)
        cout << "LOOSE";
    else
    {
        cout << "TIGHT\n";
        for (int j = 1; j <= n; ++j)
            to[mat[j]] = j;
        for (int i = 1; i <= n; ++i)
            cout << to[i] << " ";
    }
}
