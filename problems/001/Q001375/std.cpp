#include <bits/stdc++.h>
using namespace std;
int l[305], r[305], a[20];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
        cin >> l[i] >> r[i];
    string ans(n - 1, '0');
    for (int mask = 0; mask < (1 << n); ++mask)
    {
        for (int i = 1; i <= n; ++i)
            a[i] = mask >> (i - 1) & 1;
        for (int i = 1; i <= q; ++i)
        {
            if (a[l[i]] > a[r[i]])
                swap(a[l[i]], a[r[i]]);
        }
        for (int i = 1; i < n; ++i)
            if (a[i] > a[i + 1])
                ans[i - 1] = '1';
    }
    cout << ans;
}
