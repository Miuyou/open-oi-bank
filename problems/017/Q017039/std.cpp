#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n;
    cin >> n;
    long long c = 0, u = 0, v = 0, w = 0, z = 0, ans = 0;
    while (n--)
    {
        int t, x;
        cin >> t >> x;
        if (!t || t == 4)
            ans = (ans + z + w * x) % mod;
        if (!t || t == 3)
        {
            w = (w + v) % mod;
            z = (z + v * x) % mod;
        }
        if (!t || t == 2)
            v = (v + u + c * x) % mod;
        if (!t || t == 1)
            ++c, u = (u + x) % mod;
    }
    cout << ans;
}
