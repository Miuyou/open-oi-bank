#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, d;
    cin >> a >> b >> d;
    long long l = a / d + (a % d > 0), r = b / d - (b % d < 0);
    if (l > r)
        cout << "0 -1 -1";
    else
        cout << r - l + 1 << " " << l * d << " " << r * d;
}
