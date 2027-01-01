#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, a, b, d;
    cin >> n >> a >> b >> d;
    if (d > b - a)
        cout << 0;
    else if (d == b - a)
        cout << a + 1 + n - b + 1;
    else if ((a + b + d) % 2)
        cout << 0;
    else
        cout << (d ? 2 : 1);
}
