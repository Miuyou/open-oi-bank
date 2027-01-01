#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> pre[N];
int a[N], d[N], t[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        pre[v].push_back(u);
    }
    for (int c = 1; c <= k; ++c)
    {
        queue<int> q;
        for (int i = 1; i <= n; ++i)
        {
            d[i] = n;
            if (a[i] == c)
            {
                d[i] = 0;
                q.push(i);
            }
        }
        while (!q.empty())
        {
            int v = q.front();
            q.pop();
            for (int u : pre[v])
                if (d[u] == n)
                {
                    d[u] = d[v] + 1;
                    q.push(u);
                }
        }
        for (int i = 1; i <= n; ++i)
            t[i] = max(t[i], d[i]);
    }
    int ans = *min_element(t + 1, t + n + 1);
    if (ans == n)
        cout << "-1 0";
    else
        cout << ans << " " << count(t + 1, t + n + 1, ans);
}
