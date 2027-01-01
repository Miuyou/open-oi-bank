#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Edge
{
    int y, w;
};
vector<Edge> v[N];
int d[N], b[N];
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c, f;
        scanf("%d%d%d%d", &x, &y, &c, &f);
        if (c > f)
            v[x].push_back({y, c - f});
        if (f)
            v[y].push_back({x, f});
    }
    fill(d + 1, d + n + 1, -1);
    d[s] = 0;
    b[s] = INT_MAX;
    queue<int> q;
    q.push(s);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (auto [y, w] : v[x])
        {
            if (d[y] == -1)
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
            if (d[y] == d[x] + 1)
                b[y] = max(b[y], min(b[x], w));
        }
    }
    if (d[t] < 0)
        cout << -1;
    else
        cout << d[t] << " " << b[t];
}
