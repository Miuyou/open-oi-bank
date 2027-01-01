#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long H, h, d;
    cin >> H >> h >> d;
    if (H <= h)
    {
        cout << "INF";
        return 0;
    }
    long long a = d * h, b = H - h, g = gcd(a, b);
    cout << a / g << " " << b / g;
}
