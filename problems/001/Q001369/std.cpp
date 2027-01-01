#include <bits/stdc++.h>
using namespace std;
long long a[200005];

long long score(set<int> &s, int n)
{
    long long val = 0;
    for (int i : s)
        if (i >= 1 && i < n)
            val += max(a[i] - a[i + 1], 2 * (a[i + 1] - a[i]));
    return val;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int i = 1; i < n; ++i)
        ans += max(a[i] - a[i + 1], 2 * (a[i + 1] - a[i]));
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        set<int> s = {x - 1, x, y - 1, y};
        ans -= score(s, n);
        swap(a[x], a[y]);
        ans += score(s, n);
        cout << ans << '\n';
    }
}
