#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 18;
int a[N], ans[N];
bool out[N];
int main()
{
    int h, D;
    cin >> h >> D;
    int n = 1 << h;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int d = 1; d < n; d *= 2)
    {
        for (int l = 0; l < n; l += 2 * d)
        {
            int cnt[2] = {}, lo[2] = {INT_MAX, INT_MAX};
            for (int i = l; i < l + 2 * d; ++i)
                if (!out[i])
                {
                    int s = i >= l + d;
                    ++cnt[s];
                    lo[s] = min(lo[s], a[i]);
                }
            for (int i = l; i < l + 2 * d; ++i)
                if (!out[i])
                {
                    int t = i < l + d;
                    ans[i] += cnt[t];
                    if (a[i] + D < lo[t])
                        out[i] = true;
                }
        }
    }
    for (int i = 0; i < n; ++i)
        cout << ans[i] << (i + 1 < n ? ' ' : '\n');
}
