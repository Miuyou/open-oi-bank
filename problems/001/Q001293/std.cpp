#include <bits/stdc++.h>
using namespace std;
string pack(const string &s, vector<int> &pos)
{
    string t = "#";
    pos.push_back(0);
    for (int i = 0; i < (int)s.size(); ++i)
    {
        if (isalpha(s[i]))
        {
            t += tolower(s[i]);
            pos.push_back(i + 1);
        }
        else if (t.back() != '#')
        {
            t += '#';
            pos.push_back(0);
        }
    }
    if (t.back() != '#')
    {
        t += '#';
        pos.push_back(0);
    }
    return t;
}
int main()
{
    string a, b;
    getline(cin, a);
    getline(cin, b);
    vector<int> pos;
    string p = pack(a, pos);
    pos.clear();
    string s = pack(b, pos);
    int m = p.size(), cnt = 0, l = 0, r = 0;
    vector<int> f(m + 1);
    for (int i = 1, j = 0; i < m; ++i)
    {
        while (j && p[j] != p[i])
            j = f[j];
        if (p[j] == p[i])
            ++j;
        f[i + 1] = j;
    }
    for (int i = 0, j = 0; i < (int)s.size(); ++i)
    {
        while (j && p[j] != s[i])
            j = f[j];
        if (p[j] == s[i])
            ++j;
        if (j == m)
        {
            if (!cnt)
            {
                l = pos[i - m + 2];
                r = pos[i - 1];
            }
            ++cnt;
            j = f[j];
        }
    }
    cout << cnt << " " << l << " " << r;
}
