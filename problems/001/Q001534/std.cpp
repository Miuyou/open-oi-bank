#include <bits/stdc++.h>
using namespace std;
struct node
{
    long long x, y;
    int id;
} a[300010];
int ans[300010];
bool cmp(node u, node v)
{
    if (!u.y || !v.y)
        return u.y && !v.y;
    return u.x * v.y < v.x * u.y;
}
int main()
{
    int n, k = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%lld", &a[i].x, &a[i].y);
        a[i].id = i;
    }
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1 && cmp(a[i - 1], a[i]))
            k = i;
        ans[a[i].id] = k;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
