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

int a[N], freecnt, sum;
bool vis[N];
void dfs(int x)
{
    vis[x] = 1;
    if (a[x] == -1)
        freecnt++;
    else
        sum += a[x];
    for (int y : v[x])
        if (!vis[y])
            dfs(y);
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    read();
    int k = m - n;
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            freecnt = sum = 0;
            dfs(i);
            if (!freecnt && sum % 2)
            {
                puts("0");
                return 0;
            }
            k += max(1, freecnt);
        }
    int ans = 1;
    while (k--)
        ans = ans * 2 % 998244353;
    cout << ans;
}
