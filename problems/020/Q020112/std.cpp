#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    map<int, int> cnt;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++cnt[x];
    }
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        --cnt[x];
    }
    long long ans = 0;
    while (!cnt.empty())
    {
        auto it = prev(cnt.end());
        int x = it->first, d = it->second;
        if (!x)
            break;
        cnt.erase(it);
        ans += abs(d);
        if (d)
            cnt[x / 10] += d;
    }
    cout << ans << "\n";
}
