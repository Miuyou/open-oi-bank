#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long p, q = 0;
    cin >> n >> p;
    long long ans = p;
    for (int i = 2; i <= n; ++i)
    {
        int x;
        cin >> x;
        long long t = max(0LL, q) + x;
        q = p - x;
        p = t;
        ans = max(ans, max(p, q));
    }
    cout << ans;
}
