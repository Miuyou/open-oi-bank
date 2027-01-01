#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], c[N], ans[N];
int main()
{
    int n, k, m = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ++c[a[i]];
        m = max(m, a[i]);
    }
    for (int i = 1; i <= m; ++i)
    {
        int s = 0;
        for (int j = i; j <= m; j += i)
            s += c[j];
        if (s >= k)
            for (int j = i; j <= m; j += i)
                ans[j] = i;
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[a[i]] << " ";
}
