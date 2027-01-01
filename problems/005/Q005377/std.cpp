#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
int n, m, k, p[N], a[N], d[N];
bool bad[N];
vector<int> v[N];
queue<int> q;
void bfs()
{
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : v[x])
            if (d[y] < 0)
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
    }
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= k; ++i)
    {
        cin >> p[i] >> a[i];
        fill(d + 1, d + n + 1, -1);
        d[p[i]] = 0;
        q.push(p[i]);
        bfs();
        for (int j = 1; j <= n; ++j)
            if (d[j] >= 0 && d[j] < a[i])
                bad[j] = 1;
    }
    int cnt = 0;
    fill(d + 1, d + n + 1, -1);
    for (int i = 1; i <= n; ++i)
        if (!bad[i])
        {
            ++cnt;
            q.push(i);
            d[i] = 0;
        }
    bfs();
    for (int i = 1; i <= k; ++i)
        if (d[p[i]] != a[i])
        {
            puts("-1");
            return 0;
        }
    cout << cnt;
}
