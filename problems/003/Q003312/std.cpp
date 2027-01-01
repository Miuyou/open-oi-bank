#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int f[N], d[N], que[N];
int main()
{
    int n, m, l = 0, r = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &f[i]);
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    while (l < r)
    {
        int x = que[l++];
        for (auto e : v[x])
        {
            int y = e.y;
            f[y] = (f[y] + 1LL * f[x] * e.w) % mod;
            if (!--d[y])
                que[r++] = y;
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", f[i], i < n ? ' ' : '\n');
}
