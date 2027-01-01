#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, m, a[N], d[N][2];
bool vis[N][2];
struct node
{
    int x, k;
};
vector<int> v[N][2];
deque<node> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x][w].push_back(y);
        v[y][w].push_back(x);
    }
    memset(d, 63, sizeof(d));
    d[1][0] = 0;
    q.push_back({1, 0});
    while (!q.empty())
    {
        auto [x, k] = q.front();
        q.pop_front();
        if (vis[x][k])
            continue;
        vis[x][k] = 1;
        if (a[x] && d[x][k ^ 1] > d[x][k])
        {
            d[x][k ^ 1] = d[x][k];
            q.push_front({x, k ^ 1});
        }
        for (int y : v[x][k])
            if (d[y][k] > d[x][k] + 1)
            {
                d[y][k] = d[x][k] + 1;
                q.push_back({y, k});
            }
    }
    cout << (vis[n][1] ? d[n][1] : -1);
}
