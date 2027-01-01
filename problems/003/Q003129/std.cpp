#include <bits/stdc++.h>
using namespace std;
map<string, int> mp;
int main()
{
    int n, k, ans = 0;
    cin >> n >> k;
    while (n--)
    {
        string s, t;
        cin >> s;
        vector<int> len;
        for (char x : s)
        {
            int a = t.empty() || t.back() != x ? 1 : len.back() + 1;
            t += x;
            len.push_back(a);
            if (a == k)
            {
                t.resize(t.size() - k);
                len.resize(t.size());
            }
        }
        ans = max(ans, ++mp[t]);
    }
    cout << mp.size() << " " << ans << "\n";
}
