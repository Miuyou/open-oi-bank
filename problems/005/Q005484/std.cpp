#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];

const int mod = 998244353;
long long f[N][2], g[N][2], a[N][2];
void dfs(int x, int p)
{
    g[x][0] = g[x][1] = 1;
    for (int y : v[x])
        if (y != p)
        {
            dfs(y, x);
            for (int i = 0; i < 2; ++i)
            {
                long long l = f[y][0] + abs(a[x][i] - a[y][0]), r = f[y][1] + abs(a[x][i] - a[y][1]);
                f[x][i] += max(l, r);
                long long c = (l >= r ? g[y][0] : 0) + (r >= l ? g[y][1] : 0);
                g[x][i] = g[x][i] * c % mod;
            }
        }
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i][0] >> a[i][1];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    long long z = max(f[1][0], f[1][1]), c = 0;
    for (int i = 0; i < 2; ++i)
        if (f[1][i] == z)
            c += g[1][i];
    cout << z << ' ' << c % mod;
}
