#include <bits/stdc++.h>
using namespace std;
int main()
{
    double r, d;
    cin >> r >> d;
    double s = 2 * r * asin(d / (2 * r));
    printf("%.12f %.12f\n", s, 2 * acos(-1.0) * r - s);
}
