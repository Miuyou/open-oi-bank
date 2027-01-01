#include <bits/stdc++.h>
using namespace std;
struct node
{
    int t, w;
} a[100010];
bool cmp(node x, node y)
{
    return x.t * y.w < y.t * x.w;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].t, &a[i].w);
    sort(a + 1, a + n + 1, cmp);
    long long now = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        now += a[i].t;
        ans += now * a[i].w;
    }
    cout << ans;
}
