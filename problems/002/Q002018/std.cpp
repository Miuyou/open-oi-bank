#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N];
int main()
{
    int m, n, q;
    cin >> m >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    while (q--)
    {
        long long x;
        scanf("%lld", &x);
        int r = (x % m + m) % m;
        int k = lower_bound(a + 1, a + n + 1, r) - a;
        int l = k > 1 ? a[k - 1] : a[n] - m;
        int h = k <= n ? a[k] : a[1] + m;
        printf("%d\n", r - l <= h - r ? l - r : h - r);
    }
}
