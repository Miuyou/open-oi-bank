#include <bits/stdc++.h>
using namespace std;
long double f[300005];
int main()
{
    int n, k, q;
    cin >> n >> k >> q;
    f[n] = 1;
    for (int i = n; i >= k; --i)
        f[i - 1] = f[i] * (i - k) / i;
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%.15Lf\n", f[r] - f[l - 1]);
    }
}
