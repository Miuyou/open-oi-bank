#include <bits/stdc++.h>
using namespace std;
string bigger(const string &s, const string &t)
{
    int cnt[26] = {}, n = s.size(), i = 0;
    for (char c : s)
        ++cnt[c - 'a'];
    while (i < n && cnt[t[i] - 'a'])
    {
        --cnt[t[i] - 'a'];
        ++i;
    }
    for (; i >= 0; --i)
    {
        if (i < n)
        {
            for (int j = t[i] - 'a' + 1; j < 26; ++j)
            {
                if (!cnt[j])
                    continue;
                string ans = t.substr(0, i);
                ans += 'a' + j;
                --cnt[j];
                for (int k = 0; k < 26; ++k)
                    ans.append(cnt[k], 'a' + k);
                return ans;
            }
        }
        if (i > 0)
            ++cnt[t[i - 1] - 'a'];
    }
    return "";
}
int main()
{
    string s, t;
    cin >> s >> t;
    string ans = bigger(s, t);
    cout << (ans.empty() ? "NONE" : ans) << "\n";
}
