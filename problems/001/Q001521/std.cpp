#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int n, tr[N];
int sum(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += tr[x];
    return s;
}
int main()
{
    int ways = 1;
    long long ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        int l = sum(x - 1), r = i - 1 - sum(x);
        ans += min(l, r);
        if (l == r)
            ways = 2 * ways % mod;
        for (int j = x; j <= n; j += j & -j)
            ++tr[j];
    }
    cout << ans << " " << ways;
}
