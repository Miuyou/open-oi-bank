#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x, a, b;
    cin >> x >> a >> b;
    cout << 'A';
    if (x >= a)
    {
        cout << 'B';
        x -= a;
    }
    else
    {
        cout << 'C';
        x += a;
    }
    cout << 'D';
    if (x > b)
    {
        cout << 'E';
        x *= 2;
    }
    cout << "F\n"
         << x;
}
