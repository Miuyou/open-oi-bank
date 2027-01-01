#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, a, b, c, x, y, z;
    cin >> n >> a >> b >> c >> x >> y >> z;
    long long l = max({0LL, x + z - a, x + y - b, y + z - c});
    long long r = min({x, y, z, n - a - b - c + x + y + z});
    if (l > r)
        cout << "-1\n";
    else
        cout << l << " " << r << "\n";
}
