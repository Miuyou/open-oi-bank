#include <bits/stdc++.h>
using namespace std;
int a[500010];
int main()
{
    int n, w, m, l = 0, r = 0, c = 0;
    cin >> n >> w >> m;
    for (int i = 1, t; i <= n; ++i)
    {
        scanf("%d", &t);
        while (c && a[l] <= t - w)
        {
            l = (l + 1) % m;
            --c;
        }
        if (c < m)
        {
            putchar('1');
            a[r] = t;
            r = (r + 1) % m;
            ++c;
        }
        else
            putchar('0');
    }
}
