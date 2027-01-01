#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, x;
    cin >> a >> b >> x;
    if (a > b)
        swap(a, b);
    long long y = min(b, max(a, x));
    cout << y << ' ' << abs(y - x);
}
