#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    map<int, int> p;
    set<pair<int, int>> s;
    long long ans = 0;
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int &k = p[x];
        if (y > k)
            s.insert({x, y});
        while (s.erase({x, k + 1}))
        {
            ++k;
            ans += k;
        }
        cout << k << " " << ans << "\n";
    }
}
