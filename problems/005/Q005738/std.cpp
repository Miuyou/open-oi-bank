#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
const long long inf = 1LL << 60;
struct edge
{
    int y;
    long long w;
};
vector<edge> e;
vector<int> v[N];
int s, t, d[N], cur[N];
void add(int x, int y, long long w)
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
long long dfs(int x, long long f)
{
    if (x == t)
        return f;
    long long sum = 0;
    for (int &j = cur[x]; j < (int)v[x].size(); ++j)
    {
        int i = v[x][j], y = e[i].y;
        if (!e[i].w || d[y] != d[x] + 1)
            continue;
        long long k = dfs(y, min(f - sum, e[i].w));
        e[i].w -= k;
        e[i ^ 1].w += k;
        sum += k;
        if (sum == f)
            break;
    }
    return sum;
}
long long flow()
{
    long long ans = 0;
    while (bfs())
        ans += dfs(s, inf);
    return ans;
}

int n, m;
void read()
{
    scanf("%d%d", &n, &m);
    s = 1;
    t = n;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        add(x, y, 1LL * w * (m + 1) + 1);
    }
}

int main()
{
    read();
    long long ans = flow();
    cout << ans / (m + 1) << " " << ans % (m + 1);
}
