#include <bits/stdc++.h>
using namespace std;
const int N = 4010;
struct rule
{
    int l, r, k;
    bool operator<(const rule &b) const
    {
        return l > b.l;
    }
} a[N];
int main()
{
    int n, m, ans = 0;
    string s;
    cin >> n >> m >> s;
    string t(n, '0');
    for (int i = 1; i <= m; ++i)
        cin >> a[i].l >> a[i].r >> a[i].k;
    sort(a + 1, a + m + 1);
    for (int i = 1; i <= m; ++i)
    {
        auto [l, r, k] = a[i];
        for (int j = l - 1; j < r; ++j)
            k -= t[j] == '1';
        for (int j = l - 1; j < r && k > 0; ++j)
        {
            if (s[j] == '0' && t[j] == '0')
            {
                t[j] = '1';
                --k;
                ++ans;
            }
        }
        if (k > 0)
        {
            cout << "-1\n";
            return 0;
        }
    }
    cout << ans << "\n"
         << t << "\n";
}
