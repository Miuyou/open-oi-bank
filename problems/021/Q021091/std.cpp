#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int main()
{
    int n, mx = 0, ans = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (i == n && x != n)
            ans = 0;
        if (i < n && x > mx)
            ans = ans * 2 % mod;
        mx = max(mx, x);
    }
    cout << ans << "\n";
}
