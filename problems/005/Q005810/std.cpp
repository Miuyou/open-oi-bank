#include <bits/stdc++.h>
using namespace std;
long long ans, num;
void check(long long x)
{
    if (!x)
        return;
    long long v = 1;
    for (long long y = x; y; y /= 10)
        v *= y % 10;
    if (v > ans || (v == ans && x > num))
    {
        ans = v;
        num = x;
    }
}
int main()
{
    long long n;
    cin >> n;
    check(n);
    for (long long p = 1; p <= n;)
    {
        if (n / p % 10)
            check(n / p * p - 1);
        if (p > n / 10)
            break;
        p *= 10;
    }
    cout << ans << " " << num;
}
