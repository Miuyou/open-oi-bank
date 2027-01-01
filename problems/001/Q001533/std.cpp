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
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &p[i].a, &p[i].b);
        p[i].id = i;
    }
    sort(p + 1, p + n + 1, cmp);
    int t = k;
    while (t < n && p[t + 1].a == p[k].a && p[t + 1].b == p[k].b)
        t++;
    cout << t - k << "\n";
    for (int i = 1; i <= t; ++i)
    {
        if (i > 1)
            printf(" ");
        printf("%d", p[i].id);
    }
}
