#include <bits/stdc++.h>
using namespace std;
int main()
{
    double a, b, d;
    cin >> a >> b >> d;
    double k = acos(-1.0) / 180;
    double h = d / (1 / tan(a * k) - 1 / tan(b * k));
    printf("%.12f\n", h);
}
