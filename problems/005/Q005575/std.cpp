#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int n, m;
long long d[N];
bool in[N];
struct edge
{
    int y, w;
};
vector<edge> v[N];
queue<int> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> d[i];
        q.push(i);
        in[i] = 1;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        in[x] = 0;
        for (auto [y, w] : v[x])
            if (d[y] > d[x] + w)
            {
                d[y] = d[x] + w;
                if (!in[y])
                {
                    in[y] = 1;
                    q.push(y);
                }
            }
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld ", d[i]);
}
