#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], last[N], g[18][N];
vector<int> son[N];
void dfs(int x)
{
    g[0][x] = last[b[x]];
    int old = last[a[x]];
    last[a[x]] = x;
    for (int y : son[x])
        dfs(y);
    last[a[x]] = old;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            son[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    dfs(1);
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n; ++i)
            g[j][i] = g[j - 1][g[j - 1][i]];
    }
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        for (int i = 0; i < 18; ++i)
            if (k >> i & 1)
                x = g[i][x];
        cout << x << "\n";
    }
}
