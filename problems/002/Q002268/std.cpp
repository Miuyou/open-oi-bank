#include <bits/stdc++.h>
using namespace std;
string solve(const string &s, const string &tail)
{
    int cnt[10] = {}, n = (int)s.size() - 2;
    for (char c : s)
        ++cnt[c - '0'];
    for (char c : tail)
        if (--cnt[c - '0'] < 0)
            return "";
    if (n == 0)
        return tail[0] != '0' && tail < s ? tail : "";
    int i = 0;
    while (i < n && cnt[s[i] - '0'])
    {
        --cnt[s[i] - '0'];
        ++i;
    }
    if (i == n && tail < s.substr(n))
        return s.substr(0, n) + tail;
    for (; i >= 0; --i)
    {
        if (i < n)
        {
            for (int j = s[i] - '0' - 1; j >= 0; --j)
            {
                if (!cnt[j] || (!i && !j))
                    continue;
                string ans = s.substr(0, i);
                ans += '0' + j;
                --cnt[j];
                for (int k = 9; k >= 0; --k)
                    ans.append(cnt[k], '0' + k);
                return ans + tail;
            }
        }
        if (i > 0)
            ++cnt[s[i - 1] - '0'];
    }
    return "";
}
int main()
{
    string s, ans;
    cin >> s;
    if (s.size() >= 2)
        for (string t : {"00", "25", "50", "75"})
            ans = max(ans, solve(s, t));
    cout << (ans.empty() ? "NONE" : ans) << "\n";
}
