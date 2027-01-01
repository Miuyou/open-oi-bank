#include <bits/stdc++.h>
using namespace std;
int main()
{
    double a, b, x, k;
    cin >> a >> b >> x >> k;
    if (x >= a)
        cout << 0;
    else if (x <= b)
        cout << -1;
    else
        printf("%.12f\n", k * log1p((a - x) / (x - b)));
}
