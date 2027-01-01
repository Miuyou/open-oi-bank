#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, x;
    cin >> a >> b >> x;
    long long y = min(max(a, b), max(min(a, b), x));
    cout << y << ' ' << abs(y - x);
}
