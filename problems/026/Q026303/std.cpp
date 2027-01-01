#include <bits/stdc++.h>
using namespace std;
const int N = 20;
const long long mod = 1000000007;
int n, m, id[N], to[N][2];
long long a[N][N];
bool vis[N], ok[N];
vector<int> e[N], g[N];

void dfs(int u, vector<int> h[], bool f[])
{
    f[u] = true;
    for (int v : h[u])
        if (!f[v])
            dfs(v, h, f);
}

long long inv(long long x)
{
    long long s = 1;
    for (int k = mod - 2; k; k >>= 1)
    {
        if (k & 1)
            s = s * x % mod;
        x = x * x % mod;
    }
    return s;
}

int main()
{
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        for (int &j : to[i])
        {
            cin >> j;
            e[i].push_back(j);
            g[j].push_back(i);
        }
    }
    dfs(1, e, vis);
    dfs(n, g, ok);
    for (int i = 1; i < n; ++i)
        if (vis[i])
        {
            if (!ok[i])
            {
                cout << -1 << '\n';
                return 0;
            }
            id[i] = ++m;
        }
    for (int i = 1; i < n; ++i)
        if (vis[i])
        {
            int u = id[i];
            a[u][u] = a[u][m + 1] = 2;
            for (int j : to[i])
                if (j != n)
                {
                    int v = id[j];
                    a[u][v] = (a[u][v] + mod - 1) % mod;
                }
        }
    for (int i = 1; i <= m; ++i)
    {
        int p = i;
        while (!a[p][i])
            ++p;
        swap(a[p], a[i]);
        long long v = inv(a[i][i]);
        for (int j = i; j <= m + 1; ++j)
            a[i][j] = a[i][j] * v % mod;
        for (int k = 1; k <= m; ++k)
            if (k != i)
            {
                long long t = a[k][i];
                for (int j = i; j <= m + 1; ++j)
                    a[k][j] = (a[k][j] - a[i][j] * t % mod + mod) % mod;
            }
    }
    cout << (m ? a[1][m + 1] : 0) << '\n';
}
