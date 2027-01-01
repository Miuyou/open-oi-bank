#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long c;
int k;
long long calc(initializer_list<int> lens)
{
    long long f[7] = {1};
    for (int d : lens)
        for (int i = 6; i >= 0; --i)
            f[i] = (f[i] * c + (i >= d ? f[i - d] : 0)) % mod;
    return f[k];
}
int main()
{
    cin >> c >> k;
    long long ans = calc({1, 1, 1, 1, 1, 1}) + 3 * calc({1, 1, 2, 2}) + 8 * calc({3, 3});
    cout << ans % mod * 83333334 % mod << "\n";
}
