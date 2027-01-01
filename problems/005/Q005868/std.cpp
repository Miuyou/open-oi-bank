#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, k;
    cin >> a >> b >> k;
    if (a == b)
    {
        puts("-1");
        return 0;
    }
    long long c = lcm(a, b), l = 1, r = 2 * k * min(a, b);
    while (l < r)
    {
        long long m = (l + r) / 2;
        if (m / a + m / b - 2 * (m / c) >= k)
            r = m;
        else
            l = m + 1;
    }
    cout << l;
}
