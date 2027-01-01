#include <bits/stdc++.h>
using namespace std;
int f[1000010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = i; j <= n; j += i)
            ++f[j];
    long long ans = 0;
    for (int i = 1; i < n; ++i)
        ans += 1LL * f[i] * f[n - i];
    cout << ans;
}
