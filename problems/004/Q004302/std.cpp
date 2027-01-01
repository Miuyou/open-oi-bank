#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N];
long long sum[N];
int main()
{
    int n, q, s = 0, m = 0;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        s ^= a[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        int t = a[i] ^ s;
        if (t < a[i])
            b[++m] = a[i] - t;
    }
    sort(b + 1, b + m + 1);
    for (int i = 1; i <= m; ++i)
        sum[i] = sum[i - 1] + b[i];
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int x = lower_bound(b + 1, b + m + 1, l) - b - 1;
        int y = upper_bound(b + 1, b + m + 1, r) - b - 1;
        printf("%d %lld\n", y - x, sum[y] - sum[x]);
    }
}
