#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long f[N], cnt[N], ans = LLONG_MIN, sum;
void dfs(int x, int fa)
{
    cnt[x] = 1;
    for (auto e : v[x])
    {
        int y = e.y;
        if (y == fa)
            continue;
        dfs(y, x);
        long long t = f[y] + e.w, s = t + f[x];
        if (s > ans)
        {
            ans = s;
            sum = cnt[y] * cnt[x];
        }
        else if (s == ans)
            sum += cnt[y] * cnt[x];
        if (t > f[x])
        {
            f[x] = t;
            cnt[x] = cnt[y];
        }
        else if (t == f[x])
            cnt[x] += cnt[y];
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dfs(1, 0);
    cout << ans << " " << sum;
}
