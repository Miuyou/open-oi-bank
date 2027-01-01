#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, c, d;
    cin >> a >> b >> c >> d;
    a = max(0LL, a - c);
    cout << c + d + (2 * b + a + 3) / 4;
}
