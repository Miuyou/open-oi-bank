#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<int, int> a[N];
long long s[N], w[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].first;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].second;
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        auto [x, c] = a[i];
        s[i] = s[i - 1] + 1LL * x * c;
        w[i] = w[i - 1] + c;
    }
    while (q--)
    {
        int x;
        cin >> x;
        int k = upper_bound(a + 1, a + n + 1, make_pair(x, INT_MAX)) - a - 1;
        cout << x * w[k] - s[k] + s[n] - s[k] - x * (w[n] - w[k]) << "\n";
    }
}
