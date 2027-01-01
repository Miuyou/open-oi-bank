#include <bits/stdc++.h>
using namespace std;
struct node
{
    int t, b, id;
} a[300010];
int ans[300010];
bool cmp(node x, node y)
{
    if (x.t != y.t)
        return x.t < y.t;
    return x.id < y.id;
}
int main()
{
    int n, k = 0, now = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &a[i].t, &a[i].b);
        a[i].id = i;
    }
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        if (i < n && a[i].t == a[i + 1].t)
            continue;
        if (a[i].b != now)
            ans[++k] = a[i].id;
        now = a[i].b;
    }
    printf("%d\n", k);
    for (int i = 1; i <= k; ++i)
        printf("%d%c", ans[i], i == k ? '\n' : ' ');
}
