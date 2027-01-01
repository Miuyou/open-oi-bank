#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b, k, lim[2];
    cin >> a >> b >> k >> lim[0] >> lim[1];
    for (int first = 0; first <= 1; ++first)
    {
        int cnt[2] = {a, b}, seg[2];
        seg[first] = (k + 2) / 2;
        seg[1 - first] = (k + 1) / 2;
        bool ok = true;
        for (int i = 0; i < 2; ++i)
        {
            if (cnt[i] < seg[i] || cnt[i] > 1LL * lim[i] * seg[i])
                ok = false;
        }
        if (!ok)
            continue;
        string ans;
        for (int i = 0; i <= k; ++i)
        {
            int c = (first + i) % 2;
            --seg[c];
            int x;
            if (!c)
                x = min(lim[c], cnt[c] - seg[c]);
            else
                x = max(1LL, cnt[c] - 1LL * lim[c] * seg[c]);
            ans.append(x, char('0' + c));
            cnt[c] -= x;
        }
        cout << ans;
        return 0;
    }
    cout << -1;
}
