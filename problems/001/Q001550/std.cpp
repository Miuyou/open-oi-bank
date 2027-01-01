#include <bits/stdc++.h>
using namespace std;
int a[300010], n;
int findpos(int x)
{
    int l = 1, r = n + 1;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (a[mid] >= x)
            r = mid;
        else
            l = mid + 1;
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
        int p = findpos(x);
        if (p > 1 && (p > n || x - a[p - 1] <= a[p] - x))
            p = findpos(a[p - 1]);
        printf("%d %d\n", p, abs(a[p] - x));
    }
}
