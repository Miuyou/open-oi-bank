#include <bits/stdc++.h>
using namespace std;
int main()
{
    int r, a, b, k;
    cin >> r >> a >> b >> k;
    int t = 360 * k + (b - a + 360) % 360;
    double pi = acos(-1.0);
    double area = pi * r * r * min(t, 360) / 360;
    double len = pi * r * t / 180;
    printf("%.12f %.12f\n", area, len);
}
