#include <bits/stdc++.h>
using namespace std;
int a[110], p[110];
int main()
{
    int n, k, m = 0;
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        int j = ++m;
        while (j > 1 && a[j - 1] < x)
        {
            a[j] = a[j - 1];
            p[j] = p[j - 1];
            --j;
        }
        a[j] = x;
        p[j] = i;
        int ans = 0;
        if (m > k)
            ans = p[m--];
        printf("%d%c", ans, i == n ? '\n' : ' ');
    }
}
