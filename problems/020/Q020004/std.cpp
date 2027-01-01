#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    set<pair<long long, int>> s;
    for (int i = 1; i <= n; ++i)
    {
        int h;
        cin >> h;
        s.insert({h, i});
    }
    while (m--)
    {
        long long l, r, d, sum = 0;
        cin >> l >> r >> d;
        int cnt = 0;
        while (l <= r)
        {
            auto p = s.lower_bound({l, 0});
            if (p == s.end() || p->first > r)
                break;
            ++cnt;
            sum += p->second;
            l = p->first + d;
            s.erase(p);
        }
        cout << cnt << " " << sum << "\n";
    }
}
