#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, c, d;
    cin >> a >> b >> c >> d;
    __int128 x = (__int128)a * d, y = (__int128)c * b;
    if (x > y)
        cout << "FIRST";
    else if (x < y)
        cout << "SECOND";
    else
        cout << "EQUAL";
}
