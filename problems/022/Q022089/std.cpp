#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, k, a[N], cnt[N], pre[N];
int main()
{
    cin >> n >> k;
    long long ans = 0;
    int l = 1, m = 0;
    for (int r = 1; r <= n; ++r)
    {
        cin >> a[r];
        if (!cnt[a[r]]++)
            ++m;
        while (m > k)
        {
            int x = a[l++];
            ++pre[x];
            if (!--cnt[x])
                --m;
        }
        ans += pre[a[r]];
    }
    cout << ans;
}
