#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], l[N], r[N];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        ++r[a[i]];
    }
    long long same = 0;
    int p = 1;
    for (int j = 1; j <= n; ++j)
    {
        if (j > d)
        {
            int x = a[j - d];
            same += r[x];
            ++l[x];
        }
        while (p <= n && p < j + d)
        {
            int x = a[p++];
            same -= l[x];
            --r[x];
        }
        int x = a[j];
        long long left = max(0, j - d) - l[x], right = n - p + 1 - r[x];
        long long ans = left * right - same + 1LL * l[x] * r[x];
        printf("%lld%c", ans, j == n ? '\n' : ' ');
    }
}
