#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> g[N];
int deg[N], when[N];
long long a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
        ++deg[u];
        ++deg[v];
    }
    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (deg[i] <= 1)
        {
            when[i] = 1;
            q.push(i);
        }
    long long ans = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : g[x])
        {
            if (when[y] && when[y] <= when[x])
                continue;
            a[y] += a[x];
            ans += a[x];
            a[x] = 0;
            if (!when[y] && --deg[y] == 1)
            {
                when[y] = when[x] + 1;
                q.push(y);
            }
        }
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << a[i];
    }
}
