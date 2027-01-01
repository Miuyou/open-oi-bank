#include <bits/stdc++.h>
using namespace std;
struct edge
{
    int y, w;
};
vector<edge> v[105];
long double p[105], g[105];
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    while (m--)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
    }
    p[t] = 1;
    for (int i = n; i; --i)
    {
        if (i == t || v[i].empty())
            continue;
        for (auto e : v[i])
        {
            p[i] += p[e.y];
            g[i] += g[e.y] + e.w * p[e.y];
        }
        p[i] /= v[i].size();
        g[i] /= v[i].size();
    }
    if (p[s] == 0)
        cout << "Impossible";
    else
        printf("%.12Lf\n", g[s] / p[s]);
}
