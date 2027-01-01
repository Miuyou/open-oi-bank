#include <bits/stdc++.h>
using namespace std;
long long a, b, c, d;
long long read()
{
    long long x, y, z;
    cin >> x >> y >> z;
    return a * x + b * y + c * z + d;
}
int main()
{
    cin >> a >> b >> c >> d;
    long long x = read(), y = read();
    if (!x && !y)
        cout << "ALL";
    else if ((x > 0 && y > 0) || (x < 0 && y < 0))
        cout << "NONE";
    else
    {
        long long p = abs(x), q = abs(x - y);
        long long g = gcd(p, q);
        cout << p / g << " " << q / g;
    }
}
