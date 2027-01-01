#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n;
    cin >> n;
    long long f = 1, g = 0, h = 0;
    while (n--)
    {
        long long a;
        scanf("%lld", &a);
        h = (h * (a + 1) + 2 * g * a) % mod;
        g = (g * (a + 1) + f * a) % mod;
        f = f * (a + 1) % mod;
    }
    cout << (g + h) % mod;
}
