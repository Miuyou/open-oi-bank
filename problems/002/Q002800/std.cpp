#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
const long long inf = 1LL << 60;
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long d[N];
bool inq[N];
queue<int> q;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[y].push_back({x, w});
    }
    fill(d + 1, d + n + 1, inf);
    d[n] = 0;
    q.push(n);
    inq[n] = true;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        inq[x] = false;
        for (auto e : v[x])
        {
            int y = e.y;
            long long t = max(0LL, d[x] + e.w);
            if (t >= d[y])
                continue;
            d[y] = t;
            if (!inq[y])
            {
                q.push(y);
                inq[y] = true;
            }
        }
    }
    cout << (d[1] == inf ? -1 : d[1]);
}
