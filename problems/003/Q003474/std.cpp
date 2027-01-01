#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int d[N], cnt[N], que[N];
long double f[N];
int main()
{
    int n, m, s, l = 0, r = 0;
    cin >> n >> m >> s;
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[y].push_back({x, w});
        ++d[x];
    }
    for (int i = 1; i <= n; ++i)
    {
        cnt[i] = d[i];
        if (!d[i])
            que[r++] = i;
    }
    while (l < r)
    {
        int x = que[l++];
        for (auto e : v[x])
        {
            int y = e.y;
            f[y] += (e.w + f[x]) / d[y];
            if (!--cnt[y])
                que[r++] = y;
        }
    }
    printf("%.12Lf\n", f[s]);
}
