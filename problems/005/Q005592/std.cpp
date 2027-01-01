#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, d[N][2];
struct node
{
    int x, k;
};
vector<int> v[N];
queue<node> q;
int main()
{
    int Q;
    cin >> n >> m >> Q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    memset(d, -1, sizeof(d));
    d[1][0] = 0;
    q.push({1, 0});
    while (!q.empty())
    {
        auto [x, k] = q.front();
        q.pop();
        for (int y : v[x])
            if (d[y][k ^ 1] < 0)
            {
                d[y][k ^ 1] = d[x][k] + 1;
                q.push({y, k ^ 1});
            }
    }
    while (Q--)
    {
        int x;
        long long t;
        cin >> x >> t;
        int z = d[x][t & 1];
        puts(z >= 0 && z <= t && (!t || !v[1].empty()) ? "YES" : "NO");
    }
}
