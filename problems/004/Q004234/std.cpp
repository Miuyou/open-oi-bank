#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long x[5005];
int main()
{
    int n;
    cin >> n;
    long long ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i];
        for (int j = 1; j < i; ++j)
            ans = ans * ((x[i] - x[j]) % mod + mod) % mod;
    }
    cout << ans;
}
