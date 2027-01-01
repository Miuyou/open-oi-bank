#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
vector<int> v[N];
int w[N], a[N], b[N], u[N], r[N], tot;
long long f[N][N];
void dfs(int x)
{
    int i = ++tot;
    u[i] = x;
    for (int y : v[x])
        dfs(y);
    r[i] = tot + 1;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p >> w[i] >> a[i] >> b[i];
        if (p)
            v[p].push_back(i);
    }
    dfs(1);
    for (int i = n; i >= 1; --i)
    {
        int x = u[i];
        for (int j = 0; j <= m; ++j)
        {
            f[i][j] = b[x] + f[r[i]][j];
            if (j >= w[x])
                f[i][j] = max(f[i][j], a[x] + f[i + 1][j - w[x]]);
        }
    }
    cout << f[1][m];
}
