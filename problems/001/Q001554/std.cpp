#include <bits/stdc++.h>
using namespace std;
int a[200010], b[200010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    n = unique(a + 1, a + n + 1) - a - 1;
    for (int i = 1; i <= n; ++i)
        b[i] = a[i] - i;
    while (q--)
    {
        int l;
        long long k;
        scanf("%d%lld", &l, &k);
        int cnt = lower_bound(a + 1, a + n + 1, l) - a - 1;
        k += l - 1 - cnt;
        int p = lower_bound(b + 1, b + n + 1, k) - b - 1;
        printf("%lld\n", k + p);
    }
}
