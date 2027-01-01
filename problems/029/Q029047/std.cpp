#include <bits/stdc++.h>
using namespace std;
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        long long x, y;
        cin >> x >> y;
        long long a = abs(x), b = abs(y);
        bool pos = x != 0 && y != 0 && (x > 0) == (y > 0);
        bool root = y != 0 && (x == 0 || pos);
        bool angle = y != 0 && a <= b;
        cout << (root ? "OK" : "DOMAIN") << ' ';
        cout << (pos ? "OK" : "DOMAIN") << ' ';
        cout << (angle ? "OK" : "DOMAIN") << ' ';
        cout << (a <= 2147483647LL ? "INT" : "WIDE") << ' ' << a << ' ';
        cout << (b <= 2147483647LL ? "INT" : "WIDE") << ' ' << b << '\n';
    }
}
