#include <bits/stdc++.h>
using namespace std;
int main()
{
    double x, y;
    cin >> x >> y;
    double a = atan2(x, y) * 180 / acos(-1.0);
    if (a < 0)
        a += 360;
    cout << fixed << setprecision(12) << a;
}
