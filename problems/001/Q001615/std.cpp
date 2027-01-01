#include <bits/stdc++.h>
using namespace std;
struct node
{
    int t, d;
} a[200010];
bool cmp(node x, node y)
{
    return x.d > y.d;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].t, &a[i].d);
    sort(a + 1, a + n + 1, cmp);
    long long now = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        now += a[i].t;
        ans = max(ans, now + a[i].d);
    }
    cout << ans;
}
