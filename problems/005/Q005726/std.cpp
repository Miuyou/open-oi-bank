#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
int n, tot, vis[N], mat[N];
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

int k;
void read()
{
    scanf("%d%d", &n, &k);
    while (k--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
}
int solve()
{
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++tot;
        if (dfs(i))
            ++ans;
    }
    return ans;
}

int d[N];
queue<int> q;
int main()
{
    read();
    if (solve() < n)
    {
        puts("NONE");
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        for (int y : v[i])
            if (mat[y] != i)
                ++d[mat[y]];
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    int cnt = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        ++cnt;
        for (int y : v[x])
            if (mat[y] != x && !--d[mat[y]])
                q.push(mat[y]);
    }
    puts(cnt == n ? "ONE" : "MANY");
}
