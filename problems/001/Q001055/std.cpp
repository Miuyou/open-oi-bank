#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b, c;
    cin >> a >> b >> c;
    int t = c;
    c = b;
    b = a;
    a = t;
    cout << a << ' ' << b << ' ' << c << '\n';
    cout << a - b << '\n';
}
