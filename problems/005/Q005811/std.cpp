#include <bits/stdc++.h>
using namespace std;
bool ok(long long x)
{
    for (long long y = x; y; y /= 10)
    {
        int d = y % 10;
        if (d && x % d)
            return 0;
    }
    return 1;
}
int main()
{
    long long n;
    cin >> n;
    while (!ok(n))
        ++n;
    cout << n;
}
