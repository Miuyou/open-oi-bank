#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<int, int> p[N];
int x[N];
long long s[N], t[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> p[i].first >> p[i].second;
    sort(p + 1, p + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        x[i] = p[i].first;
        s[i] = s[i - 1] + p[i].second;
        t[i] = t[i - 1] + 1LL * x[i] * p[i].second;
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int a = lower_bound(x + 1, x + n + 1, l) - x;
        int b = upper_bound(x + 1, x + n + 1, (l + r) / 2) - x;
        int c = upper_bound(x + 1, x + n + 1, r) - x;
        long long u = t[b - 1] - t[a - 1] - l * (s[b - 1] - s[a - 1]);
        long long v = r * (s[c - 1] - s[b - 1]) - t[c - 1] + t[b - 1];
        cout << u + v << "\n";
    }
}
