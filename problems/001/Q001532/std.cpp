#include <bits/stdc++.h>
using namespace std;
struct node
{
    int a, b, id;
} p[200010];
bool cmp(node x, node y)
{
    if (x.a != y.a)
        return x.a > y.a;
    if (x.b != y.b)
        return x.b < y.b;
    return x.id < y.id;
}
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &p[i].a, &p[i].b);
        p[i].id = i;
    }
    sort(p + l, p + r + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            printf(" ");
        printf("%d", p[i].id);
    }
}
