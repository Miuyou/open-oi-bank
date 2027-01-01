#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, a = 0, b = 0, w = 1;
    cin >> n;
    while (n)
    {
        a += n % 10 * w;
        n /= 10;
        b += n % 10 * w;
        n /= 10;
        w *= 10;
    }
    cout << a << ' ' << b;
}
