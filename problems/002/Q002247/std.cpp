#include <bits/stdc++.h>
using namespace std;
int a[5010];
int main()
{
    int n, q, m;
    cin >> n >> q >> m;
    a[0] = 1 % m;
    for (int i = 1; i <= n; ++i)
        for (int j = i; j >= 1; --j)
            a[j] = (a[j] + a[j - 1]) % m;
    for (int i = 1; i <= n; ++i)
        a[i] = (a[i] + a[i - 1]) % m;
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int t = a[r] - (l ? a[l - 1] : 0);
        if (t < 0)
            t += m;
        printf("%d\n", t);
    }
}
