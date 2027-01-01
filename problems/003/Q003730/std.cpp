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
int nxt[N];
char s[N], t[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k >> (s + 1) >> (t + 1);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = n + 1; j <= n + k; ++j)
        {
            if (s[i] == '1')
                v[j].push_back(i);
            if (t[i] == '1')
                v[i].push_back(j);
        }
    }
    if (match(n + k) != n + k)
    {
        cout << "NO";
        return 0;
    }
    for (int i = 1; i <= n + k; ++i)
        nxt[mat[i]] = i;
    cout << "YES\n";
    for (int i = n + 1; i <= n + k; ++i)
    {
        vector<int> path;
        for (int x = nxt[i]; x <= n; x = nxt[x])
            path.push_back(x);
        cout << path.size();
        for (int x : path)
            cout << " " << x;
        cout << "\n";
    }
}
