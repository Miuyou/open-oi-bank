#include <bits/stdc++.h>
using namespace std;
struct node
{
    int a, b;
} p[300010];
bool cmp(node x, node y)
{
    bool u = x.a <= x.b, v = y.a <= y.b;
    if (u != v)
        return u;
    if (u)
        return x.a < y.a;
    return x.b > y.b;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &p[i].a, &p[i].b);
    sort(p + 1, p + n + 1, cmp);
    long long sum = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans = max(ans, p[i].a - sum);
        sum += p[i].b - p[i].a;
    }
    cout << ans;
}
