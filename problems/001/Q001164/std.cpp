#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        int lo = x, hi = x;
        long long sum = x;
        for (int j = 2; j <= m; ++j)
        {
            cin >> x;
            lo = min(lo, x);
            hi = max(hi, x);
            sum += x;
        }
        cout << sum - lo - hi << '\n';
    }
}
