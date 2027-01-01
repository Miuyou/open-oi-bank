#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, c;
    cin >> a >> b >> c;
    if (a > c)
        swap(a, c);
    if (b > c)
        swap(b, c);
    if (a + b <= c)
        cout << "NONE";
    else if (a * a + b * b == c * c)
        cout << "RIGHT";
    else if (a * a + b * b < c * c)
        cout << "OBTUSE";
    else
        cout << "ACUTE";
}
