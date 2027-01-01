#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long d;
    cin >> n >> d;
    long long p = -1, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long t;
        cin >> t;
        p = max(p + 1, (t + d - 1) / d);
        ans = max(ans, p * d - t);
    }
    cout << p * d << ' ' << ans;
}
