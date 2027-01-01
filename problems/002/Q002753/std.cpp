#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int d[N], cnt;
bool vis[N];
void dfs(int x)
{
    vis[x] = 1;
    cnt++;
    for (auto y : v[x])
        if (!vis[y])
            dfs(y);
}
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    d[s]++;
    d[t]--;
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        d[x]--;
        d[y]++;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int a = 0, b = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!d[i])
            continue;
        if (d[i] == 1 && !a)
            a = i;
        else if (d[i] == -1 && !b)
            b = i;
        else
        {
            puts("0");
            return 0;
        }
    }
    if (a)
    {
        v[a].push_back(b);
        v[b].push_back(a);
    }
    dfs(s);
    for (int i = 1; i <= n; ++i)
    {
        if ((i == t || !v[i].empty()) && !vis[i])
        {
            puts("0");
            return 0;
        }
    }
    cout << (a ? 1 : cnt);
}
