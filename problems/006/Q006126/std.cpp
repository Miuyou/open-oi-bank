#include <bits/stdc++.h>
using namespace std;
long long countsum(long long n)
{
    long long m = sqrt(n), s = 0;
    while ((m + 1) * (m + 1) <= n)
        ++m;
    while (m * m > n)
        --m;
    for (long long i = 1; i <= m; ++i)
        s += n / i;
    return s * 2 - m * m;
}
int main()
{
    long long k;
    cin >> k;
    long long l = 1, r = k;
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (countsum(mid) >= k)
            r = mid;
        else
            l = mid + 1;
    }
    cout << l << " " << k - countsum(l - 1);
}
