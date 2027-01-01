#include <bits/stdc++.h>
using namespace std;
string show(int x)
{
    if (x == 0)
        return "0";
    string s;
    for (int i = 30; i >= 0; --i)
    {
        if (!(x >> i & 1))
            continue;
        if (!s.empty())
            s += '+';
        s += '2';
        if (i != 1)
            s += "(" + show(i) + ")";
    }
    return s;
}
map<string, int> id;
long long check(const string &s)
{
    int depth = 0, last = 60, start = 0, n = s.size();
    long long ans = 0;
    for (int i = 0; i <= n; ++i)
    {
        if (i == n || (s[i] == '+' && depth == 0))
        {
            auto it = id.find(s.substr(start, i - start));
            if (it == id.end() || it->second >= last)
                return -1;
            last = it->second;
            ans += 1LL << last;
            start = i + 1;
        }
        else if (s[i] == '(')
            ++depth;
        else if (s[i] == ')')
        {
            if (!depth)
                return -1;
            --depth;
        }
    }
    return depth ? -1 : ans;
}
int main()
{
    int q;
    cin >> q;
    for (int i = 0; i < 60; ++i)
    {
        string t = i == 1 ? "2" : "2(" + show(i) + ")";
        id[t] = i;
    }
    while (q--)
    {
        string s;
        cin >> s;
        cout << check(s) << "\n";
    }
}
