#include <bits/stdc++.h>
using namespace std;
int main()
{
    string a, b;
    cin >> a >> b;
    if (a == "-")
        a = "";
    long long x = 0, y = 0, p = 1, q = 1;
    for (char c : a)
    {
        x = x * 10 + (c - '0');
        p *= 10;
    }
    for (char c : b)
    {
        y = y * 10 + (c - '0');
        q *= 10;
    }
    long long u = x * (q - 1) + y, v = p * (q - 1);
    long long g = gcd(u, v);
    cout << u / g << " " << v / g;
}
