#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long l, r;
    cin >> n >> l >> r;
    set<long long> s;
    s.insert(0);
    long long sum = 0;
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        sum += x;
        auto it = s.lower_bound(sum - r);
        if (it != s.end() && *it <= sum - l)
        {
            ++ans;
            s.clear();
        }
        s.insert(sum);
    }
    cout << ans;
}
