#include <bits/stdc++.h>
using namespace std;
const int N = 4010;
vector<int> g[N];
int col[N];
void readGraph(int n, int m)
{
    fill(col + 1, col + n + 1, -1);
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
}
bool color(int x, vector<int> &a)
{
    a.push_back(x);
    col[x] = 0;
    for (int i = 0; i < int(a.size()); ++i)
    {
        int u = a[i];
        for (int v : g[u])
        {
            if (col[v] < 0)
            {
                col[v] = col[u] ^ 1;
                a.push_back(v);
            }
            else if (col[u] == col[v])
                return false;
        }
    }
    return true;
}
vector<int> part[N];
int a[N], b[N], ans[N];
bool f[N][N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    readGraph(n, m);
    int t = 0;
    for (int x = 1; x <= n; ++x)
        if (col[x] < 0)
        {
            ++t;
            if (!color(x, part[t]))
            {
                cout << -1;
                return 0;
            }
            for (int v : part[t])
            {
                if (!col[v])
                    ++a[t];
                else
                    ++b[t];
            }
        }
    f[t + 1][0] = true;
    for (int i = t; i >= 1; --i)
    {
        for (int j = 0; j <= k; ++j)
        {
            if (j >= a[i] && f[i + 1][j - a[i]])
                f[i][j] = true;
            if (j >= b[i] && f[i + 1][j - b[i]])
                f[i][j] = true;
        }
    }
    if (!f[1][k])
    {
        cout << -1;
        return 0;
    }
    int left = k;
    for (int i = 1; i <= t; ++i)
    {
        int c = left >= b[i] && f[i + 1][left - b[i]] ? 1 : 0;
        for (int v : part[i])
            ans[v] = col[v] == c;
        left -= c ? b[i] : a[i];
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i];
}
