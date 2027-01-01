#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> g[N], rev[N];
int a[N], b[N];
int prefix(int n, vector<int> e[], int deg[])
{
    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (!deg[i])
            q.push(i);
    int ans = n, cnt = 0;
    while (!q.empty())
    {
        if (q.size() > 1 && ans == n)
            ans = cnt;
        int u = q.front();
        q.pop();
        ++cnt;
        for (int v : e[u])
            if (--deg[v] == 0)
                q.push(v);
    }
    return cnt < n ? -1 : ans;
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int k, x;
        cin >> k >> x;
        for (int i = 1; i < k; ++i)
        {
            int y;
            cin >> y;
            g[x].push_back(y);
            rev[y].push_back(x);
            ++a[y];
            ++b[x];
            x = y;
        }
    }
    int l = prefix(n, g, a), r = prefix(n, rev, b);
    cout << l << " " << r;
}
