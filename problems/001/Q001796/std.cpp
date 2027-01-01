#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
struct node
{
    long long l, r;
    int a, b;
} p[N];
bool cmp(node x, node y)
{
    if (x.l != y.l)
        return x.l < y.l;
    return x.a > y.a;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%lld%d%d", &p[i].l, &p[i].r, &p[i].a, &p[i].b);
    sort(p + 1, p + n + 1, cmp);
    long long l = p[1].l, r = p[1].r, sum = 0;
    int t = p[1].b, ans = 1;
    for (int i = 2; i <= n; ++i)
    {
        auto [x, y, a, b] = p[i];
        if (x > r || (x == r && !t && !a))
        {
            sum += r - l;
            ans++;
            l = x;
            r = y;
            t = b;
        }
        else if (y > r)
        {
            r = y;
            t = b;
        }
        else if (y == r)
            t |= b;
    }
    cout << ans << " " << sum + r - l;
}
