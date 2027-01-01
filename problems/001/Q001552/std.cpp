#include <bits/stdc++.h>
using namespace std;
int a[300010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    sort(a, a + n);
    while (q--)
    {
        int l, r, x, y;
        scanf("%d%d%d%d", &l, &r, &x, &y);
        int *p = x ? lower_bound(a, a + n, l) : upper_bound(a, a + n, l);
        int *t = y ? upper_bound(a, a + n, r) : lower_bound(a, a + n, r);
        printf("%d\n", max(0, int(t - p)));
    }
}
