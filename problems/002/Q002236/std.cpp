#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, a, b, c, x, y, z, t;
    cin >> n >> a >> b >> c >> x >> y >> z >> t;
    long long two = x + y + z - 3 * t;
    long long one = a + b + c - 2 * two - 3 * t;
    cout << n - one - two - t << " " << one << " " << two << " " << t;
}
