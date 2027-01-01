#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long m, l, r;
    cin >> n >> m >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        m = gcd(m, x);
    }
    cout << r / m - (l + m - 1) / m + 1;
}
