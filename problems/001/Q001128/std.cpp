#include <bits/stdc++.h>
using namespace std;
int main()
{
    int t, a, x, b, y;
    cin >> t >> a >> x >> b >> y;
    if (x > t)
    {
        if (y > t)
            cout << "VOID";
        else
            cout << "B";
    }
    else if (y > t)
        cout << "A";
    else if (a != b)
        cout << (a > b ? "A" : "B");
    else if (x != y)
        cout << (x < y ? "A" : "B");
    else
        cout << "DRAW";
}
