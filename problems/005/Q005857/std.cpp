#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q;
    long long x, g = 0, y;
    cin >> n >> q >> x;
    for (int i = 2; i <= n; ++i)
    {
        cin >> y;
        g = gcd(g, y - x);
    }
    while (q--)
    {
        cin >> y;
        cout << gcd(g, x + y) << "\n";
    }
}
