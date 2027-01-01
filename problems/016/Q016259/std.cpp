#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int n, m, k, l[N], u[N], a[N], c[N];
long long calc(int x)
{
    if (x < 0)
        return 0;
    fill(c + 1, c + m + 1, 0);
    int p = 1, yes = 0, over = 0;
    long long ans = 0;
    for (int r = 1; r <= n; ++r)
    {
        int j = a[r];
        ++c[j];
        yes += (c[j] == l[j]);
        over += (c[j] == u[j] + 1);
        while (yes > x || over)
        {
            j = a[p++];
            yes -= (c[j] == l[j]);
            over -= (c[j] == u[j] + 1);
            --c[j];
        }
        ans += r - p + 1;
    }
    return ans;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> l[i];
    for (int i = 1; i <= m; ++i)
        cin >> u[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    cout << calc(k) - calc(k - 1);
}
