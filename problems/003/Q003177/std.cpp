#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, a, b, c;
    cin >> n >> a >> b >> c;
    long long l = 0, r = n;
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (a * (2 * mid + 1) + b >= 0)
            r = mid;
        else
            l = mid + 1;
    }
    long long t = l;
    if (l < n && a * (2 * l + 1) + b == 0)
        ++t;
    cout << a * l * l + b * l + c << " " << l << " " << t;
}
