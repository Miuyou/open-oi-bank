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
int ans[300010];
int main()
{
    int n, t = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].l, &a[i].r);
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
        if (!t || a[i].l > ans[t])
            ans[++t] = a[i].r;
    cout << t << "\n";
    for (int i = 1; i <= t; ++i)
    {
        if (i > 1)
            printf(" ");
        printf("%d", ans[i]);
    }
}
