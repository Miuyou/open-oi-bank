#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, c, d;
    cin >> a >> b >> c >> d;
    long long x = c * b - a * d, y = b * d;
    long long g = gcd(abs(x), y);
    cout << x / g << "/" << y / g;
}
