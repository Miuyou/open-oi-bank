#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b, x;
    cin >> a >> b >> x;
    bool on;
    if (a < b)
        on = a <= x && x < b;
    else
        on = x >= a || x < b;
    if (on)
        cout << "ON";
    else
        cout << "OFF";
}
