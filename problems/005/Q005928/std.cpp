#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long long ans = 0, k = 1;
    int m = 0;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        while (x % 2 == 0)
        {
            k *= 2;
            x /= 2;
        }
        ans += x;
        m = max(m, x);
    }
    cout << ans + (k - 1) * m;
}
