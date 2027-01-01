#include <bits/stdc++.h>
using namespace std;
const int M = 200000;
int a[6010], f[2 * M + 1];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int k = d + 2; k < n; ++k)
    {
        int j = k - d;
        for (int i = 1; i < j; ++i)
            ++f[a[i] + a[j] + M];
        for (int l = k + 1; l <= n; ++l)
            ans += f[a[k] + a[l] + M];
    }
    cout << ans;
}
