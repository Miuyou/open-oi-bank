#include <bits/stdc++.h>
using namespace std;
long long s[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    if (s[n] % 2)
    {
        cout << 0;
        return 0;
    }
    long long h = s[n] / 2, c = 0, ans = 0;
    map<long long, pair<int, long long>> f;
    for (int k = 1; k < n; ++k)
    {
        auto p = f.find(s[k] - h);
        if (p != f.end())
            ans += c * p->second.first - p->second.second;
        if (s[k] == h)
            ++c;
        auto &v = f[s[k]];
        ++v.first;
        v.second += c;
    }
    cout << ans;
}
