#include <bits/stdc++.h>
using namespace std;
bool smaller(const string &a, const string &b)
{
    if (a.size() != b.size())
        return a.size() < b.size();
    return a < b;
}
int main()
{
    int n;
    cin >> n;
    map<string, int> cnt;
    while (n--)
    {
        string s;
        cin >> s;
        int m = s.size();
        for (int i = 0; i < m;)
        {
            if (!isdigit(s[i]))
            {
                ++i;
                continue;
            }
            int j = i;
            while (j < m && isdigit(s[j]))
                ++j;
            while (i + 1 < j && s[i] == '0')
                ++i;
            ++cnt[s.substr(i, j - i)];
            i = j;
        }
    }
    string ans = "-1";
    int best = 0;
    for (const auto &[s, c] : cnt)
        if (c > best || (c == best && smaller(s, ans)))
            best = c, ans = s;
    cout << ans << " " << best;
}
