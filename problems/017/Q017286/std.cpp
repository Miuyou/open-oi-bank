#include <bits/stdc++.h>
using namespace std;
const int N = 1010, M = 3010;
struct edge
{
    int x, y, c, w;
    bool operator<(const edge &e) const
    {
        return w < e.w;
    }
} a[M];
int n, m, k, p[N], sz[N];
int find(int x)
{
    return p[x] == x ? x : p[x] = find(p[x]);
}
int work(int l, int r, int c)
{
    for (int i = 1; i <= n; ++i)
        p[i] = i, sz[i] = 1;
    int cnt = 0, sum = 0;
    for (int t = 0; t < 2; ++t)
    {
        for (int i = l; i <= r; ++i)
            if (a[i].c == (c ^ t))
            {
                int x = find(a[i].x), y = find(a[i].y);
                if (x == y)
                    continue;
                if (sz[x] < sz[y])
                    swap(x, y);
                sz[x] += sz[y];
                p[y] = x;
                sum += a[i].c;
                if (++cnt == n - 1)
                    return sum;
            }
    }
    return -1;
}
bool check(int l, int r)
{
    if (r - l + 1 < n - 1)
        return 0;
    int t = work(l, r, 1);
    return t >= k && work(l, r, 0) <= k;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> a[i].x >> a[i].y >> a[i].c >> a[i].w;
    sort(a + 1, a + m + 1);
    int ans = -1;
    for (int l = 1, r = 1; l <= m; ++l)
    {
        r = max(r, l + n - 2);
        while (r <= m && !check(l, r))
            ++r;
        if (r > m)
            break;
        int d = a[r].w - a[l].w;
        if (ans == -1 || d < ans)
            ans = d;
    }
    cout << ans;
}
