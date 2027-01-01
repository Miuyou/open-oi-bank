#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, a[N], c[N], flag;
vector<int> v[N];
bool dfs(int x, int t)
{
    c[x] = t;
    if (a[x] != -1)
    {
        if (flag != -1 && flag != (a[x] ^ t))
            return 0;
        flag = a[x] ^ t;
    }
    for (int y : v[x])
    {
        if (c[y] != -1)
        {
            if (c[y] == t)
                return 0;
        }
        else if (!dfs(y, t ^ 1))
            return 0;
    }
    return 1;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    memset(c, -1, sizeof(c));
    int ans = 1;
    for (int i = 1; i <= n; ++i)
        if (c[i] < 0)
        {
            flag = -1;
            if (!dfs(i, 0))
            {
                puts("0");
                return 0;
            }
            if (flag == -1)
                ans = ans * 2 % 998244353;
        }
    cout << ans;
}
