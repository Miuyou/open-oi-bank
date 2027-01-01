#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, d;
    cin >> n >> m >> d;
    int g = gcd(m, d);
    map<vector<int>, int> cnt;
    long long ans = 0;
    while (n--)
    {
        string s;
        cin >> s;
        vector<int> a(g * 3);
        for (int j = 0; j < m; ++j)
            ++a[j % g * 3 + s[j] - '0'];
        vector<int> b = a;
        for (int j = 0; j < g; ++j)
            swap(b[3 * j], b[3 * j + 2]);
        auto it = cnt.find(b);
        if (it != cnt.end())
            ans += it->second;
        ++cnt[a];
    }
    cout << ans;
}
