#include <bits/stdc++.h>
using namespace std;
int main()
{
    int L, d, q;
    cin >> L >> d >> q;
    set<int> s = {0, L};
    int ans = L / d;
    while (q--)
    {
        int t, x;
        cin >> t >> x;
        auto it = s.lower_bound(x);
        if (t && *it != x)
        {
            int l = *prev(it), r = *it;
            ans += (x - l) / d + (r - x) / d - (r - l) / d;
            s.insert(x);
        }
        else if (!t && *it == x)
        {
            int l = *prev(it), r = *next(it);
            ans += (r - l) / d - (x - l) / d - (r - x) / d;
            s.erase(it);
        }
        cout << ans << "\n";
    }
}
