#include <bits/stdc++.h>
using namespace std;
const int N = 3010, inf = 1000000000;
struct edge
{
    int y, w;
};
vector<edge> e;
vector<int> v[N];
int s, t, d[N], cur[N];
void add(int x, int y, int w)
{
    v[x].push_back(e.size());
    e.push_back({y, w});
    v[y].push_back(e.size());
    e.push_back({x, 0});
}
bool bfs()
{
    memset(d, 0, sizeof d);
    memset(cur, 0, sizeof cur);
    queue<int> q;
    q.push(s);
    d[s] = 1;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int i : v[x])
        {
            int y = e[i].y;
            if (e[i].w && !d[y])
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
        }
    }
    return d[t] != 0;
}
int dfs(int x, int f)
{
    if (x == t)
        return f;
    int sum = 0;
    for (int &j = cur[x]; j < (int)v[x].size(); ++j)
    {
        int i = v[x][j], y = e[i].y;
        if (!e[i].w || d[y] != d[x] + 1)
            continue;
        int k = dfs(y, min(f - sum, e[i].w));
        e[i].w -= k;
        e[i ^ 1].w += k;
        sum += k;
        if (sum == f)
            break;
    }
    return sum;
}
int flow()
{
    int ans = 0;
    while (bfs())
        ans += dfs(s, inf);
    return ans;
}

int main()
{
    int n, m;
    cin >> n >> m;
    t = n + 1;
    int sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        if (a > 0)
        {
            add(s, i, a);
            sum += a;
        }
        else
            add(i, t, -a);
    }
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        add(x, y, inf);
    }
    cout << sum - flow() << '\n';
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        if (d[i])
            ++cnt;
    cout << cnt;
    for (int i = 1; i <= n; ++i)
        if (d[i])
            cout << ' ' << i;
}
