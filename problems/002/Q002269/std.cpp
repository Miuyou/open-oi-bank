#include <bits/stdc++.h>
using namespace std;
string bigger(const string &s, const string &t, bool equal)
{
    int cnt[26] = {}, n = s.size(), i = 0;
    for (char c : s)
        ++cnt[c - 'a'];
    while (i < n && cnt[t[i] - 'a'])
    {
        --cnt[t[i] - 'a'];
        ++i;
    }
    if (i == n && equal)
        return t;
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
string mirror(const string &s, const string &mid)
{
    return s + mid + string(s.rbegin(), s.rend());
}
int main()
{
    string s, half, mid;
    cin >> s;
    int cnt[26] = {};
    for (char c : s)
        ++cnt[c - 'a'];
    for (int i = 0; i < 26; ++i)
    {
        if (cnt[i] % 2)
            mid += 'a' + i;
        half.append(cnt[i] / 2, 'a' + i);
    }
    if (mid.size() > 1)
    {
        cout << "NONE\n";
        return 0;
    }
    string t = s.substr(0, half.size());
    string left = bigger(half, t, mirror(t, mid) > s);
    cout << (left.empty() ? "NONE" : mirror(left, mid)) << "\n";
}
