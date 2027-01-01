#include <bits/stdc++.h>
using namespace std;
struct node
{
    int x, id;
} a[300010];
bool cmp(node u, node v)
{
    if (u.x != v.x)
        return u.x < v.x;
    return u.id < v.id;
}
int main()
{
    int n, t = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i].x);
        a[i].id = i;
    }
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
        if (t < 2 || a[t - 1].x != a[i].x)
            a[++t] = a[i];
    printf("%d\n", t);
    for (int i = 1; i <= t; ++i)
    {
        if (i > 1)
            printf(" ");
        printf("%d", a[i].id);
    }
}
