#include <bits/stdc++.h>
using namespace std;
int h[200010];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    int g = gcd(a, b);
    for (int i = 1; i <= n; ++i)
    {
        cin >> h[i];
        h[i] %= g;
    }
    sort(h + 1, h + n + 1);
    int ans = h[n] - h[1];
    for (int i = 2; i <= n; ++i)
        ans = min(ans, g - h[i] + h[i - 1]);
    cout << ans;
}
