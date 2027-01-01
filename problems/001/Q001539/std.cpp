#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], b[N], x[N * 2], d[N * 2];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
        scanf("%d", &b[i]);
    int i = 1, j = 1, k = 0;
    while (i <= n || j <= m)
    {
        int v, c = 0;
        if (j > m || (i <= n && a[i] < b[j]))
            v = a[i];
        else
            v = b[j];
        while (i <= n && a[i] == v)
            i++, c++;
        while (j <= m && b[j] == v)
            j++, c--;
        if (c)
            x[++k] = v, d[k] = c;
    }
    printf("%d\n", k);
    for (int t = 1; t <= k; ++t)
        printf("%d %d\n", x[t], d[t]);
}
