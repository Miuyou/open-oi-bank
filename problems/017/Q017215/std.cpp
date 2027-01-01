#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], w[N], a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int i = n; i > 1; --i)
    {
        if (a[i] % 2)
            ans += w[i];
        a[p[i]] += a[i];
    }
    cout << ans;
}
