#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
const long long inf = 1LL << 60;
vector<int> v[N];
int a[N], q[N], sz[N], tot;
long long f[N][N];
void dfs(int x)
{
    q[++tot] = x;
    sz[x] = 1;
    for (auto y : v[x])
    {
        dfs(y);
        sz[x] += sz[y];
    }
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
    {
        int x;
        cin >> x;
        v[x].push_back(i);
    }
    dfs(1);
    fill(f[n + 1] + 1, f[n + 1] + k + 1, inf);
    for (int i = n; i >= 1; --i)
    {
        int x = q[i];
        for (int j = 0; j <= k; ++j)
        {
            f[i][j] = f[i + 1][j];
            if (a[x] >= 0 && j >= sz[x])
                f[i][j] = min(f[i][j], f[i + sz[x]][j - sz[x]] + a[x]);
        }
    }
    if (f[1][k] == inf)
        cout << -1;
    else
        cout << f[1][k];
}
