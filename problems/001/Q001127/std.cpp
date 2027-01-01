#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b, c, d;
    cin >> a >> b >> c >> d;
    if (a == c && b == d)
        cout << "SAME";
    else if ((a <= c && d <= b) || (c <= a && b <= d))
        cout << "INSIDE";
    else if (max(a, c) > min(b, d))
        cout << "NONE";
    else if (max(a, c) == min(b, d))
        cout << "ONE";
    else
        cout << "MORE";
}
