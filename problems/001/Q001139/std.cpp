#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k, c;
    long long s = 0, ans = 0;
    cin >> n >> k >> c;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s += x;
        if (i % k == 0 || i == n)
        {
            ans += (s + c - 1) / c;
            s = 0;
        }
    }
    cout << ans;
}
