#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long d[300010];
int main()
{
    int n;
    cin >> n;
    long long now = 0;
    for (int i = 0; i < n; ++i)
    {
        int l, r, k;
        scanf("%d%d%d", &l, &r, &k);
        long long v = (i ? now : 1) * k % mod;
        if (i + l <= n)
            d[i + l] += v;
        if (i + r < n)
            d[i + r + 1] -= v;
        now = ((now + d[i + 1]) % mod + mod) % mod;
        printf("%lld%c", now, i + 1 == n ? '\n' : ' ');
    }
}
