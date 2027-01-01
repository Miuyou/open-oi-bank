#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    int x, y;
    bool operator<(const node &b) const
    {
        if (x != b.x)
            return x < b.x;
        return y > b.y;
    }
} a[N];
int d[N];
int main()
{
    int n, k, m = 0, ans = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].x >> a[i].y;
        if (a[i].x > a[i].y)
            swap(a[i].x, a[i].y);
    }
    int x = a[k].x, y = a[k].y;
    for (int i = 1; i <= n; ++i)
    {
        if (i == k || (a[i].x < x && a[i].y < y) || (a[i].x > x && a[i].y > y))
            a[++m] = a[i];
    }
    sort(a + 1, a + m + 1);
    for (int i = 1; i <= m; ++i)
    {
        int p = lower_bound(d + 1, d + ans + 1, a[i].y) - d;
        d[p] = a[i].y;
        ans = max(ans, p);
    }
    cout << ans;
}
