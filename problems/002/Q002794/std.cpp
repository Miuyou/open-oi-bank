#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int d[N];
bool inq[N];
queue<int> q;
int main()
{
    int n, m, k, a;
    cin >> n >> m >> k >> a;
    while (m--)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
    }
    fill(d + 1, d + n + 1, -1);
    d[1] = a;
    q.push(1);
    inq[1] = true;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        inq[x] = false;
        for (auto e : v[x])
        {
            int y = e.y, t = min(k, d[x] - e.w);
            if (t <= d[y])
                continue;
            d[y] = t;
            if (!inq[y])
            {
                inq[y] = true;
                q.push(y);
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << d[i] << " ";
}
