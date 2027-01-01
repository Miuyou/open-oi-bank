#include <bits/stdc++.h>
using namespace std;
const int N = 6010;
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
map<long long, int> id;
int p[N][3];
char ans[N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long a, b;
        cin >> a >> b;
        long long w[] = {a + b, a - b, a * b};
        for (int j = 0; j < 3; ++j)
        {
            if (!id.count(w[j]))
                id[w[j]] = ++m;
            p[i][j] = id[w[j]];
            v[i].push_back(p[i][j]);
        }
    }
    if (match(n) < n)
    {
        cout << "NO";
        return 0;
    }
    for (int y = 1; y <= m; ++y)
    {
        int x = mat[y];
        if (!x)
            continue;
        for (int j = 0; j < 3; ++j)
        {
            if (p[x][j] == y)
                ans[x] = "+-*"[j];
        }
    }
    cout << (ans + 1);
}
