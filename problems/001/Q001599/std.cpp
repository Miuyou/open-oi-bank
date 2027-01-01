#include <bits/stdc++.h>
using namespace std;
struct node
{
    int l, r;
} a[300010];
bool cmp(node x, node y)
{
    return x.r < y.r;
}
int main()
{
    int n, ed = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        scanf("%d%d%d", &a[i].l, &a[i].r, &d);
        a[i].r += d;
    }
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
        if (a[i].l >= ed)
        {
            ans++;
            ed = a[i].r;
        }
    cout << ans;
}
