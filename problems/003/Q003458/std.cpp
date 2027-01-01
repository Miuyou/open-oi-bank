#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long sum[N];
double f[N];
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        sum[x] += w;
    }
    f[s] = 1;
    for (int x = 1; x <= n; ++x)
    {
        for (auto e : v[x])
            f[e.y] += f[x] * e.w / sum[x];
    }
    printf("%.12f\n", f[t]);
}
