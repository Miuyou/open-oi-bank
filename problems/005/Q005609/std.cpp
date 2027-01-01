#include <bits/stdc++.h>
using namespace std;
const int N = 1210;
int n, m, k, d[N][N], mark[N], tot;
vector<int> v[N];
struct node
{
    int x, y;
};
queue<node> q;
int head[N][N], to[100010], nxt[100010];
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
        int x, y, z;
        cin >> x >> y >> z;
        to[i] = z;
        nxt[i] = head[x][y];
        head[x][y] = i;
    }
    memset(d, -1, sizeof(d));
    d[0][1] = 0;
    q.push({0, 1});
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        if (y == n)
        {
            cout << d[x][y];
            return 0;
        }
        ++tot;
        for (int i = head[x][y]; i; i = nxt[i])
            mark[to[i]] = tot;
        for (int z : v[y])
            if (mark[z] != tot && d[y][z] == -1)
            {
                d[y][z] = d[x][y] + 1;
                q.push({y, z});
            }
    }
    puts("-1");
}
