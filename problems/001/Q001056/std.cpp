#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b;
    cin >> a >> b;
    int t = a / 2;
    a -= t;
    b += t;
    t = b / 3;
    b -= t;
    a += t;
    cout << a << ' ' << b;
}
