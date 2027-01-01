#include <bits/stdc++.h>
using namespace std;
const int N = 600000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int d[N];
bool vis[N];
deque<int> q;
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    int tot = n;
    while (m--)
    {
        int k;
        scanf("%d", &k);
        for (int i = 1; i <= k; ++i)
        {
            int x;
            scanf("%d", &x);
            tot++;
            v[x].push_back({tot, 1});
            v[tot].push_back({x, 0});
            if (i > 1)
                v[tot - 1].push_back({tot, 0});
        }
    }
    fill(d + 1, d + tot + 1, tot + 1);
    d[s] = 0;
    q.push_back(s);
    while (!q.empty())
    {
        int x = q.front();
        q.pop_front();
        if (vis[x])
            continue;
        vis[x] = 1;
        for (auto e : v[x])
        {
            if (d[e.y] <= d[x] + e.w)
                continue;
            d[e.y] = d[x] + e.w;
            if (e.w)
                q.push_back(e.y);
            else
                q.push_front(e.y);
        }
    }
    cout << (vis[t] ? d[t] : -1);
}
