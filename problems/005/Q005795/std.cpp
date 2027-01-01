#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, b, d;
    cin >> n >> b >> d;
    long long x = n + 1, k = b * 10;
    long long ans = x / k * b + min(b, max(0LL, x % k - b * d));
    if (!d && b > 1)
        ans -= min(b, x);
    cout << ans;
}
