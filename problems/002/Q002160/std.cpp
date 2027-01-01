#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long h, x;
    cin >> h >> x;
    long long a = x * x, b = h * h - a;
    long long g = gcd(a, b);
    cout << a / g << " " << b / g;
}
