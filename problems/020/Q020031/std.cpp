#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x, a, ans = 0;
    cin >> x >> a;
    while (x >= a)
    {
        long long u = x / a;
        long long k = x % a / u + 1;
        x -= k * u;
        ans += k;
    }
    cout << ans << " " << x;
}
