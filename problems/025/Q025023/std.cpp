#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long a[2 * N];

int main()
{
    int n, k, d;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> d;
        int t = i == 1 ? 0 : k;
        for (int j = 1; j <= t; ++j)
            a[j] += d;
        for (int j = 1; j <= k; ++j)
            cin >> a[t + j];
        if (i > 1)
            nth_element(a + 1, a + k + 1, a + 2 * k + 1);
        long long ans = 0;
        for (int j = 1; j <= k; ++j)
            ans += a[j];
        cout << ans << "\n";
    }
}
