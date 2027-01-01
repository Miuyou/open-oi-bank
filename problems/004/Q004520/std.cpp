#include <bits/stdc++.h>
using namespace std;
int s[1000005];
int main()
{
    int n, m, a = 0;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++s[x];
        a = max(a, x);
    }
    for (int i = 1; i <= a; ++i)
        s[i] += s[i - 1];
    for (int d = 1; d <= m; ++d)
    {
        long long ans = 0;
        for (int l = 0; l <= a; l += d)
        {
            int r = min(a, l + d - 1);
            int c = s[r] - (l ? s[l - 1] : 0);
            ans += 1LL * c * (c - 1) / 2;
        }
        printf("%lld%c", ans, d == m ? '\n' : ' ');
    }
}
