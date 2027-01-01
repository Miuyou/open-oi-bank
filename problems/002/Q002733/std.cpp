#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int A = 1, B = 1, pos[N];
long long d[N], a[N], b[N], len;
void dfs(int x, int fa)
{
    pos[x] = x;
    for (auto e : v[x])
    {
        int y = e.y;
        if (y == fa)
            continue;
        dfs(y, x);
        long long t = d[y] + e.w;
        if (t + d[x] > len)
        {
            len = t + d[x];
            A = pos[x];
            B = pos[y];
        }
        if (t > d[x])
        {
            d[x] = t;
            pos[x] = pos[y];
        }
    }
}
void get(int x, int fa, long long s[])
{
    for (auto e : v[x])
    {
        if (e.y == fa)
            continue;
        s[e.y] = s[x] + e.w;
        get(e.y, x, s);
    }
}
int main()
{
    int n;
    long long R, ans = 0;
    cin >> n >> R;
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dfs(1, 0);
    get(A, 0, a);
    get(B, 0, b);
    for (int x = 1; x <= n; ++x)
    {
        for (auto e : v[x])
        {
            int y = e.y;
            if (x > y)
                continue;
            long long l = 0, r = e.w;
            if (a[x] < a[y])
                r = min(r, R - a[x]);
            else
                l = max(l, a[x] - R);
            if (b[x] < b[y])
                r = min(r, R - b[x]);
            else
                l = max(l, b[x] - R);
            ans += max(0LL, r - l);
        }
    }
    cout << ans;
}
