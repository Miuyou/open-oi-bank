#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[N][19], a[N], h[N], pre[N], c[N];
long long s[N];
vector<int> v[N];
int lca(int x, int y)
{
    for (int i = 18; i >= 0; --i)
    {
        if (f[x][i] != f[y][i])
            x = f[x][i], y = f[y][i];
    }
    return f[x][0];
}
void dfs(int x)
{
    int d = h[x];
    if (a[x])
    {
        ++c[x];
        s[x] += d;
        if (pre[d])
        {
            int y = lca(pre[d], x);
            --c[y];
            s[y] -= d;
        }
        pre[d] = x;
    }
    for (int y : v[x])
        dfs(y);
}
int main()
{
    int n;
    cin >> n;
    for (int x = 1; x <= n; ++x)
    {
        cin >> f[x][0];
        if (x > 1)
        {
            v[f[x][0]].push_back(x);
            h[x] = h[f[x][0]] + 1;
        }
        for (int j = 1; j <= 18; ++j)
            f[x][j] = f[f[x][j - 1]][j - 1];
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    dfs(1);
    for (int i = n; i > 1; --i)
    {
        c[f[i][0]] += c[i];
        s[f[i][0]] += s[i];
    }
    for (int i = 1; i <= n; ++i)
        cout << s[i] - 1LL * h[i] * c[i] << " ";
}
