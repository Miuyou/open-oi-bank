#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b;
    cin >> a >> b;
    b /= gcd(a, b);
    int k = 0;
    while (b % 2 == 0)
    {
        ++k;
        b /= 2;
    }
    cout << (b == 1 ? k : -1);
}
