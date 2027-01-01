#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], d[N];
long long a[N], b[N];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> d[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int x = n; x >= 1; --x)
    {
        if (a[x] < d[x])
        {
            ++ans;
            a[x] = b[x];
        }
        else
            a[x] = min(a[x] - d[x], b[x]);
        if (x > 1)
            a[p[x]] += a[x];
    }
    cout << ans << " " << a[1];
}
