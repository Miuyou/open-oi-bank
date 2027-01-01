#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long u, v;
    cin >> u >> v;
    long long x = 2 * u * v, y = u + v;
    long long g = gcd(x, y);
    cout << x / g << " " << y / g;
}
