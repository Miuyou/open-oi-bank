#include <bits/stdc++.h>
using namespace std;
int main()
{
    double w, h, x, y, a;
    cin >> w >> h >> x >> y >> a;
    cout << fixed << setprecision(12) << min(min(x / w, y / h), sqrt(a / (w * h)));
}
