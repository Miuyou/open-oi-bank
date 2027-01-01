#include <bits/stdc++.h>
using namespace std;
struct node
{
    long long s;
    int len, same;
} a[500010];
__int128 cmp(node x, node y)
{
    return (__int128)x.s * y.len - (__int128)y.s * x.len;
}
int main()
{
    int n, t = 0;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        int v;
        scanf("%d", &v);
        node x = {v, 1, 1};
        while (t && cmp(a[t], x) > 0)
        {
            x.s += a[t].s;
            x.len += a[t].len;
            t--;
        }
        x.same = x.len;
        if (t && cmp(a[t], x) == 0)
            x.same += a[t].same;
        a[++t] = x;
        printf("%d %d\n", x.len, x.same);
    }
}
