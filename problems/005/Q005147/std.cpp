#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], s[N], t[N], ans[N];
int main()
{
    int n, l = 0, r = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        while (r && a[t[r]] < a[i])
        {
            ans[t[r]] = i - t[r];
            --r;
        }
        int k = l;
        while (l && a[s[l]] < a[i])
            --l;
        for (int j = l + 1; j <= k; ++j)
            t[++r] = s[j];
        s[++l] = i;
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
