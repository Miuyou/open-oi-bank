#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int a[N][8], len[N], p[N];
bool inq[N];
queue<int> q;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &len[i]);
        for (int j = 0; j < len[i]; ++j)
            scanf("%d", &a[i][j]);
        q.push(i);
        inq[i] = true;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        inq[x] = false;
        for (auto e : v[x])
        {
            int y = e.y, need = a[x][p[x]] + e.w;
            if (a[y][p[y]] >= need)
                continue;
            while (p[y] < len[y] && a[y][p[y]] < need)
                p[y]++;
            if (p[y] == len[y])
            {
                cout << -1;
                return 0;
            }
            if (!inq[y])
            {
                q.push(y);
                inq[y] = true;
            }
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += a[i][p[i]];
    cout << ans;
}
