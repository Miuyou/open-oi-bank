#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int c[N];
bool dfs(int x, int t)
{
    c[x] = t;
    for (int y : v[x])
    {
        if (c[y] == t)
            return 0;
        if (!c[y] && !dfs(y, 3 - t))
            return 0;
    }
    return 1;
}
int main()
{
    cin >> n >> m;
    read();
    int ans = 1;
    for (int i = 1; i <= n; ++i)
        if (!c[i] && !v[i].empty())
        {
            if (!dfs(i, 1))
            {
                puts("0");
                return 0;
            }
            ans = ans * 2 % 998244353;
        }
    cout << ans;
}
