#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n, k;
    cin >> n >> k;
    if (n == 1)
    {
        cout << 1;
        return 0;
    }
    int m = n - k;
    if (m < k)
    {
        cout << 0;
        return 0;
    }
    long long ans = 1;
    for (int i = 2; i < m; ++i)
        ans = ans * i % mod;
    for (int i = 0; i < k; ++i)
        ans = ans * (m - i) % mod;
    cout << ans;
}
