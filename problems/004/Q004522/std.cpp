#include <bits/stdc++.h>
using namespace std;
int s[1000005];
int main()
{
    int n, a = 0;
    long long k;
    scanf("%d%lld", &n, &k);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++s[x];
        a = max(a, x);
        k += x;
    }
    if (k / n >= a)
    {
        printf("%lld\n", k / n);
        return 0;
    }
    for (int i = 1; i <= a; ++i)
        s[i] += s[i - 1];
    int ans = 1;
    for (int d = 1; d <= k / n; ++d)
    {
        long long sum = 0;
        for (int r = d; r - d < a; r += d)
        {
            int cnt = s[min(a, r)] - s[r - d];
            sum += 1LL * cnt * r;
        }
        if (sum <= k)
            ans = d;
    }
    printf("%d\n", ans);
}
