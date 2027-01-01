#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, d = 1;
    cin >> n;
    for (long long p = 2; p * p <= n; ++p)
        if (n % p == 0)
        {
            d = n / p;
            break;
        }
    cout << d << " " << n - d << " " << n - d;
}
