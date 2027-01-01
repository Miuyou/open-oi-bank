#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N], f[19][N];
int main()
{
    int n, q, m;
    cin >> n >> q >> m;
    for (int i = 0; i < n; ++i)
    {
        scanf("%d", &a[i]);
        a[i] %= m;
    }
    for (int k = 0; (1 << k) < n; ++k)
    {
        int d = 1 << k;
        for (int mid = d; mid < n; mid += d * 2)
        {
            f[k][mid - 1] = a[mid - 1];
            for (int i = mid - 2; i >= mid - d; --i)
                f[k][i] = 1LL * a[i] * f[k][i + 1] % m;
            f[k][mid] = a[mid];
            for (int i = mid + 1; i < mid + d && i < n; ++i)
                f[k][i] = 1LL * f[k][i - 1] * a[i] % m;
        }
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        l--;
        r--;
        if (l == r)
            printf("%d\n", a[l]);
        else
        {
            int k = 31 - __builtin_clz(l ^ r);
            printf("%lld\n", 1LL * f[k][l] * f[k][r] % m);
        }
    }
}
