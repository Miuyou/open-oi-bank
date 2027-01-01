#include <bits/stdc++.h>
using namespace std;
int rate[200005];
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w, k, d, p = 100;
        cin >> w >> k >> d;
        while (k--)
        {
            int x;
            cin >> x;
            p = min(p, x);
        }
        while (d--)
        {
            int j;
            cin >> j;
            p = min(p, rate[j]);
        }
        rate[i] = p;
        ans += 1LL * w * p / 100;
    }
    cout << ans;
}
