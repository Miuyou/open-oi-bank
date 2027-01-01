#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m;
    cin >> n >> m;
    long long l = 0, r = n;
    while (l < r)
    {
        long long x = (l + r) / 2;
        if (x * (x - 1) / 2 >= m)
            r = x;
        else
            l = x + 1;
    }
    cout << max(0LL, n - 2 * m) << " " << n - l;
}
