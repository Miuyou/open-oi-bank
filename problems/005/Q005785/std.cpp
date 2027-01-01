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

int b[N];
void limit(int x, int y, int l, int r)
{
    add(x, y, r - l);
    b[x] -= l;
    b[y] += l;
}
bool check(int n)
{
    s = n + 1;
    t = s + 1;
    int a = 0, c = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (b[i] > 0)
        {
            add(s, i, b[i]);
            a += b[i];
        }
        else if (b[i] < 0)
        {
            add(i, t, -b[i]);
            c -= b[i];
        }
    }
    return a == c && flow() == a;
}

int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    int u = n + m + 1, w = u + 1;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        limit(u, i, l, r);
    }
    for (int i = 1; i <= m; ++i)
    {
        int l, r;
        cin >> l >> r;
        limit(n + i, w, l, r);
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            char c;
            cin >> c;
            limit(i, n + j, c == '1', c != '0');
        }
    limit(w, u, k, k);
    puts(check(w) ? "Yes" : "No");
}
