#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    long long u = x1 - x2, v = y1 - y2;
    cout << u * u + v * v;
}
