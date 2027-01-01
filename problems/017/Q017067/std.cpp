#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n;
    long long f = 0, g, c = 1;
    cin >> n >> g;
    for (int i = 2; i <= n; ++i)
    {
        int x;
        cin >> x;
        f = (2 * f + g) % mod;
        g = (c + g) * x % mod;
        c = 2 * c % mod;
    }
    cout << (f + g) % mod;
}
