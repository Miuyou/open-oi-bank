#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int n, m, vis[N], tot;
vector<int> v[N];
void dfs(int x)
{
    vis[x] = tot;
    for (int y : v[x])
        if (vis[y] != tot)
            dfs(y);
}
int main()
{
    cin >> n >> m;
    while (m--)
    {
        int i, a, j, b;
        cin >> i >> a >> j >> b;
        int x = i * 2 + a, y = j * 2 + b;
        v[x ^ 1].push_back(y);
        v[y ^ 1].push_back(x);
    }
    string s;
    for (int i = 1; i <= n; ++i)
    {
        int x = i * 2;
        ++tot;
        dfs(x);
        bool a = vis[x + 1] == tot;
        ++tot;
        dfs(x + 1);
        bool b = vis[x] == tot;
        if (a && b)
        {
            cout << "Impossible";
            return 0;
        }
        s += a ? '1' : b ? '0'
                         : '?';
    }
    cout << s;
}
