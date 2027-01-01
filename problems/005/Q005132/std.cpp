#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long x[N], y[N], a[N], b[N];
int main()
{
    int n;
    long long h, w;
    cin >> h >> w >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i];
        a[i] = x[i];
        b[i] = y[i];
    }
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);
    auto p = unique(a + 1, a + n + 1), q = unique(b + 1, b + n + 1);
    for (int i = 1; i <= n; ++i)
        cout << lower_bound(a + 1, p, x[i]) - a << " " << lower_bound(b + 1, q, y[i]) - b
             << "\n";
}
