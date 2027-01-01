#include <bits/stdc++.h>
using namespace std;
const int N = 610, M = 100010;
int n, m, a[M], b[M], c[N], pre[N], d[N];
vector<int> v[N], cyc;
bool dfs(int x)
{
    c[x] = 1;
    for (int id : v[x])
    {
        int y = b[id];
        if (!c[y])
        {
            pre[y] = id;
            if (dfs(y))
                return 1;
        }
        else if (c[y] == 1)
        {
            cyc.push_back(id);
            for (int t = x; t != y; t = a[pre[t]])
                cyc.push_back(pre[t]);
            return 1;
        }
    }
    c[x] = 2;
    return 0;
}
bool check(int ban)
{
    fill(d + 1, d + n + 1, 0);
    for (int i = 1; i <= m; ++i)
        if (i != ban)
            ++d[b[i]];
    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    int cnt = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        ++cnt;
        for (int id : v[x])
            if (id != ban && !--d[b[id]])
                q.push(b[id]);
    }
    return cnt == n;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> a[i] >> b[i];
        v[a[i]].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        if (!c[i] && dfs(i))
            break;
    int ans = cyc.empty() ? m : 0;
    for (int id : cyc)
        ans += check(id);
    cout << ans;
}
