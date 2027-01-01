#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
struct point
{
    int x, y;
} a[N];
bool cmp(point u, point v)
{
    return u.x < v.x;
}
int u[N], v[N];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].x >> a[i].y;
    sort(a + 1, a + n + 1, cmp);
    int l = 1, r = 0, p = 1, t = 0, j = 1, ans = INT_MAX, pos = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (l <= r && a[u[r]].y <= a[i].y)
            --r;
        while (p <= t && a[v[t]].y >= a[i].y)
            --t;
        u[++r] = v[++t] = i;
        while (a[u[l]].y - a[v[p]].y >= d)
        {
            if (a[i].x - a[j].x < ans)
            {
                ans = a[i].x - a[j].x;
                pos = a[j].x;
            }
            if (u[l] == j)
                ++l;
            if (v[p] == j)
                ++p;
            ++j;
        }
    }
    if (ans == INT_MAX)
        cout << -1;
    else
        cout << ans << ' ' << pos;
}
