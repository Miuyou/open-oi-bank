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
int len[N];
bool inq[N];
queue<int> q;
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
    }
    fill(d + 1, d + n + 1, inf);
    d[s] = 0;
    q.push(s);
    inq[s] = true;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        inq[x] = false;
        for (auto e : v[x])
        {
            int y = e.y;
            long long t = d[x] + e.w;
            if (t > d[y] || (t == d[y] && len[x] + 1 >= len[y]))
                continue;
            d[y] = t;
            len[y] = len[x] + 1;
            if (!inq[y])
            {
                q.push(y);
                inq[y] = true;
            }
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] == inf)
            cout << "NA\n";
        else
            cout << d[i] << " " << len[i] << "\n";
    }
}
