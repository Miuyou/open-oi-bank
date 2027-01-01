#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n;
    long long m, s = 0;
    cin >> n >> m;
    while (n--)
    {
        long long x;
        cin >> x;
        s ^= x;
    }
    if (m < s || (m - s) % 2)
    {
        cout << 0;
        return 0;
    }
    long long t = s ^ ((m - s) / 2), ans = 1;
    for (; t; t &= t - 1)
        ans = ans * 3 % mod;
    cout << ans;
}
