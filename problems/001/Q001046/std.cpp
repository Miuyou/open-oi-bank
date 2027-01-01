#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, x, y, k;
    cin >> a >> b >> x >> y >> k;
    cout << (k * (a * y + b * x) <= (a + b) * x * y ? "YES" : "NO");
}
