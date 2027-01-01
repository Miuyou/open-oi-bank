#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long f = a[1], g = -(1LL << 60), ans = g;
    for (int i = 2; i <= n; ++i)
    {
        long long c;
        cin >> c;
        g = max(f, g - c) + a[i];
        f = max(0LL, f - c) + a[i];
        ans = max(ans, g);
    }
    cout << ans;
}
