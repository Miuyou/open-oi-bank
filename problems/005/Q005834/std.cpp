#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b;
    cin >> a >> b;
    if (b % a)
    {
        cout << -1;
        return 0;
    }
    long long n = b / a, x = 1;
    for (long long i = 1; i * i <= n; ++i)
        if (n % i == 0 && gcd(i, n / i) == 1)
            x = i;
    cout << a * x << " " << b / x;
}
