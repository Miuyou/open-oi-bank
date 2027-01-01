#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long b, h, m;
    cin >> b >> h >> m;
    long long u = m - h, v = u / 8 * 8, k = 1;
    if (b > u)
        k += (b - u + v - 1) / v;
    cout << k << ' ' << b + k * h;
}
