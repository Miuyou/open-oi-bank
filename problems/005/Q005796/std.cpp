#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, ans = 0;
    cin >> n;
    for (long long p = 1; p <= n; p *= 10)
        ans += n / p / 10 * p + n % p;
    cout << ans;
}
