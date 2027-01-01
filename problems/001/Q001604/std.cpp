#include <bits/stdc++.h>
using namespace std;
struct Team
{
    int l, r;
} a[300010];
bool cmp(Team x, Team y)
{
    if (x.r != y.r)
        return x.r < y.r;
    return x.l > y.l;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].l, &a[i].r);
    sort(a + 1, a + n + 1, cmp);
    int x = -2, y = -1, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        auto [l, r] = a[i];
        if (l == r)
        {
            cout << -1;
            return 0;
        }
        if (y < l)
        {
            x = r - 1;
            y = r;
            ans += 2;
        }
        else if (x < l)
        {
            x = y;
            y = r;
            ++ans;
        }
    }
    cout << ans;
}
