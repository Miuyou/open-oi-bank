#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, u, s;
    cin >> n >> u >> s;
    long long x = s % n, t = s % u;
    cout << x * (n - x) << " " << n * (s / u * u * u + t * t) - s * s << "\n";
}
