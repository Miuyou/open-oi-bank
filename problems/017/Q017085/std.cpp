#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n;
    cin >> n;
    long long q = 0, s = 0, c = 1;
    while (n--)
    {
        long long a, b;
        cin >> a >> b;
        q = ((1 + b * b) % mod * q + 2 * (a + b) % mod * s + (a * a + 1) % mod * c) % mod;
        s = ((1 + b) * s + (a + 1) * c) % mod;
        c = 2 * c % mod;
    }
    cout << q;
}
