#include <bits/stdc++.h>
using namespace std;
long long area()
{
    long long a, b, c;
    cin >> a >> b >> c;
    if (a + b <= c || a + c <= b || b + c <= a)
        return 0;
    return (a + b + c) * (a + b - c) * (a + c - b) * (b + c - a);
}
int main()
{
    long long x = area(), y = area();
    if (x > y)
        cout << "FIRST";
    else if (x < y)
        cout << "SECOND";
    else
        cout << "EQUAL";
}
