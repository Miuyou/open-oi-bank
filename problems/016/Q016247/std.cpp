#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<int, int> a[N];
long long s[N], v[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].first >> a[i].second;
    sort(a + 1, a + n + 1);
    for (int i = n; i; --i)
        v[i] = v[i + 1] + a[i].second;
    for (int i = 1; i <= n; ++i)
        s[i] = s[i - 1] + (a[i].first - a[i - 1].first) * v[i];
    while (q--)
    {
        long long x;
        cin >> x;
        if (!x)
            cout << 0 << "\n";
        else if (x > s[n])
            cout << -1 << "\n";
        else
        {
            int i = lower_bound(s + 1, s + n + 1, x) - s;
            long long t = (x - s[i - 1] + v[i] - 1) / v[i];
            cout << a[i - 1].first + t << "\n";
        }
    }
}
