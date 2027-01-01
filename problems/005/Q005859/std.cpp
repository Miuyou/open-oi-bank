#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, k;
    cin >> a >> b >> k;
    long long d = (a + b) / gcd(a, b);
    cout << (k + d - 1) / d * d;
}
