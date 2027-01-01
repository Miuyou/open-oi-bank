#include <bits/stdc++.h>
using namespace std;
long long total(long long d, long long a, long long b)
{
    return d * (2 * a + (d - 1) * b) / 2;
}
int main()
{
    int n;
    long long k, day = 0;
    cin >> n >> k;
    while (n--)
    {
        long long d, a, b;
        scanf("%lld%lld%lld", &d, &a, &b);
        long long s = total(d, a, b);
        if (s < k)
        {
            k -= s;
            day += d;
            continue;
        }
        long long l = 1, r = d;
        while (l < r)
        {
            long long mid = (l + r) / 2;
            if (total(mid, a, b) >= k)
                r = mid;
            else
                l = mid + 1;
        }
        cout << day + l;
        return 0;
    }
    cout << -1;
}
