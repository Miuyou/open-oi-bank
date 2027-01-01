#include <bits/stdc++.h>
using namespace std;
int a[500010], c[500010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        c[i] = i & -i;
    }
    int m = 1;
    while (m * 2 <= n)
        m *= 2;
    for (int i = 1, k; i <= n; ++i)
    {
        cin >> k;
        int x = 0;
        for (int j = m; j; j >>= 1)
            if (x + j <= n && c[x + j] < k)
            {
                x += j;
                k -= c[x];
            }
        printf("%d%c", a[x + 1], i == n ? '\n' : ' ');
        for (int j = x + 1; j <= n; j += j & -j)
            --c[j];
    }
}
