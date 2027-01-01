#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b, x, p, c, d;
    cin >> a >> b >> x >> p >> c >> d;
    if (d)
    {
        a += x;
        b += x * p;
    }
    b -= c;
    cout << a << ' ' << b;
}
