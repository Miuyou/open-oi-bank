#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 18;
int a[N], cnt[N + 1], lg[N + 1];
int main()
{
    int d;
    cin >> d;
    int n = 1 << d;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; i *= 2)
        lg[i] = lg[i / 2] + 1;
    for (int h = 0; h <= d; ++h)
    {
        int len = n >> h, ans = 0;
        for (int l = 0; l < n; l += len)
        {
            for (int i = l; i < l + len; ++i)
                ++cnt[a[i]];
            for (int i = l; i < l + len; ++i)
            {
                int x = a[i];
                if (cnt[x])
                {
                    ans += cnt[x] * (lg[len] - lg[cnt[x]]);
                    cnt[x] = 0;
                }
            }
        }
        if (h)
            cout << " ";
        cout << ans;
    }
}
