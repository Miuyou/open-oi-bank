#include <bits/stdc++.h>
using namespace std;
int main()
{
    int x, a, b;
    cin >> x >> a >> b;
    const int base = x;
    x += a;
    cout << x - base << ' ';
    x += b;
    cout << x - base << ' ' << x;
}
