#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, s, t, d[N], a[N], tot;
vector<int> v[N];
void dfs(int x)
{
    while (!v[x].empty())
    {
        int y = v[x].back();
        v[x].pop_back();
        dfs(y);
    }
    a[++tot] = x;
}
int main()
{
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        d[x]++;
        d[y]--;
    }
    d[s]--;
    d[t]++;
    for (int i = 1; i <= n; ++i)
    {
        if (d[i])
        {
            puts("-1");
            return 0;
        }
        sort(v[i].rbegin(), v[i].rend());
    }
    dfs(s);
    if (tot != m + 1)
    {
        puts("-1");
        return 0;
    }
    for (int i = tot; i; --i)
        printf("%d ", a[i]);
}
