#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n, q;
    cin >> n >> q;
    int p = n + 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        if (i > 1 && a[i] < a[i - 1])
            p = i;
    }
    while (q--)
    {
        int x;
        scanf("%d", &x);
        int l = lower_bound(a + 1, a + p, x) - a, r = upper_bound(a + 1, a + p, x) - a;
        int u = lower_bound(a + p, a + n + 1, x) - a, v = upper_bound(a + p, a + n + 1, x) - a;
        int pos = 0;
        if (l < r)
            pos = l;
        else if (u < v)
            pos = u;
        printf("%d %d\n", pos, r - l + v - u);
    }
}
