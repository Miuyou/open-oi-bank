#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x, y;
    cin >> x >> y;
    x = x + y;
    cout << x << ' ' << y << '\n';
    y = x - y;
    cout << x << ' ' << y << '\n';
    x = x - y;
    cout << x << ' ' << y << '\n';
}
