#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long l[N], r[N], a[N], b[N];
int main()
{
    int n;
    long long h;
    cin >> n >> h;
    l[0] = r[0] = h;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i] >> a[i] >> b[i];
    for (int i = n; i >= 1; --i)
    {
        l[i - 1] = max(l[i - 1], l[i] - b[i]);
        r[i - 1] = min(r[i - 1], r[i] + a[i]);
        if (l[i - 1] > r[i - 1])
        {
            cout << -1;
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        h = max(l[i], h - a[i]);
        if (i > 1)
            cout << " ";
        cout << h;
    }
}
