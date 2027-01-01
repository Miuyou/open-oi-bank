#include <bits/stdc++.h>
using namespace std;
const int N = 1510, M = 3510;
int n, m;

int f[N], s[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
void init()
{
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        s[i] = 1;
    }
}
bool merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return 0;
    if (s[x] < s[y])
        swap(x, y);
    f[y] = x;
    s[x] += s[y];
    return 1;
}

struct edge
{
    int x, y, l, r;
} a[M];
bool cmp(edge x, edge y)
{
    return x.r > y.r;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> a[i].x >> a[i].y >> a[i].l >> a[i].r;
    sort(a + 1, a + m + 1, cmp);
    int ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        int t = a[i].l;
        init();
        for (int j = 1; j <= m && a[j].r >= t; ++j)
            if (a[j].l <= t)
            {
                merge(a[j].x, a[j].y);
                if (find(1) == find(n))
                {
                    ans = max(ans, a[j].r - t + 1);
                    break;
                }
            }
    }
    cout << ans;
}
