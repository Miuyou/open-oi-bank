#include <bits/stdc++.h>
using namespace std;
long long countDown(long long n, long long x, long long h)
{
    if (h >= 60 || x > (n >> h))
        return 0;
    long long l = x << h;
    return min(n - l + 1, 1LL << h);
}
int main()
{
    long long n;
    int q;
    cin >> n >> q;
    while (q--)
    {
        long long x, k;
        scanf("%lld%lld", &x, &k);
        long long ans = countDown(n, x, k);
        while (x > 1 && k > 0)
        {
            --k;
            if (!k)
                ++ans;
            else
                ans += countDown(n, x ^ 1, k - 1);
            x /= 2;
        }
        printf("%lld\n", ans);
    }
}
