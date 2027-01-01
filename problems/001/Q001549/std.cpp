#include <bits/stdc++.h>
using namespace std;
int a[200010], n;
int findpos(int x, bool skip)
{
    int l = 1, r = n + 1;
    while (l < r)
    {
        int m = (l + r) / 2;
        if (a[m] < x || (skip && a[m] == x))
            l = m + 1;
        else
            r = m;
    }
    return l;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (q--)
    {
        int x;
        scanf("%d", &x);
        int l = findpos(x, 0), r = findpos(x, 1);
        if (l == r)
            printf("0 %d\n", l);
        else
            printf("%d %d\n", l, r - 1);
    }
}
