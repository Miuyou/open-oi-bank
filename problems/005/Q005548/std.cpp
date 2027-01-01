#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int deg[N], a[N], b[N];
queue<int> q;
void bfs(int x, int d[])
{
    fill(d + 1, d + n + 1, -1);
    q.push(x);
    d[x] = 0;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int y : v[u])
            if (d[y] < 0)
            {
                d[y] = d[u] + 1;
                q.push(y);
            }
    }
}
int main()
{
    int x, y;
    cin >> n >> x >> y;
    m = n;
    read();
    for (int i = 1; i <= n; ++i)
    {
        deg[i] = v[i].size();
        if (deg[i] == 1)
            q.push(i);
    }
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int z : v[u])
            if (--deg[z] == 1)
                q.push(z);
    }
    bfs(x, a);
    bfs(y, b);
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        if (deg[i] > 1 && a[i] < b[i])
            ++ans;
    cout << ans;
}
