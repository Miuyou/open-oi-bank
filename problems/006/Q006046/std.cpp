#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b;
    cin >> a >> b;
    if (gcd(a, b) > 1)
        cout << "-1 -1";
    else if (a == 1 || b == 1)
        cout << "0 0";
    else
        cout << (a - 1) * (b - 1) / 2 << " " << a * b - a - b;
}
