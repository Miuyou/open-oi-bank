#include <bits/stdc++.h>
using namespace std;
int main()
{
    double x, y, a, d;
    cin >> x >> y >> a >> d;
    a = a * acos(-1.0) / 180;
    printf("%.12f %.12f\n", x + d * cos(a), y + d * sin(a));
}
