#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, a[N], b[N];
int score(int i)
{
    return i >= 1 && i < n && a[i + 1] == a[i] + 1;
}
int main()
{
    int m, ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        b[a[i]] = i;
        ans += score(i - 1);
    }
    while (m--)
    {
        int x, p;
        cin >> x >> p;
        int u = b[x], y = a[p];
        int t[4] = {u - 1, u, p - 1, p};
        sort(t, t + 4);
        int k = unique(t, t + 4) - t;
        for (int i = 0; i < k; ++i)
            ans -= score(t[i]);
        swap(a[u], a[p]);
        swap(b[x], b[y]);
        for (int i = 0; i < k; ++i)
            ans += score(t[i]);
        cout << ans << "\n";
    }
}
