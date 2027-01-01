#include <bits/stdc++.h>
using namespace std;
struct node
{
    int l, r;
} a[300010];
bool cmp(node x, node y)
{
    return x.l < y.l;
}
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].l, &a[i].r);
    sort(a + 1, a + n + 1, cmp);
    int x = 0, i = 1, ans = 0;
    while (x < d)
    {
        int y = x;
        while (i <= n && a[i].l <= x)
        {
            y = max(y, a[i].r);
            i++;
        }
        if (y == x)
        {
            cout << -1;
            return 0;
        }
        ans++;
        x = y;
    }
    cout << ans;
}
