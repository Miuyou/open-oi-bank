#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
string normalize(string s)
{
    char id[7]{};
    char next_id = '0';
    for (char &c : s)
    {
        int x = c - '0';
        if (!id[x])
            id[x] = next_id++;
        c = id[x];
    }
    return s;
}
string change(string s, int i, char t)
{
    if (t == 'X')
        swap(s[i], s[i + 1]);
    else
    {
        char x = s[i], y = s[i + 1];
        for (char &c : s)
        {
            if (c == y)
                c = x;
        }
        if (t == 'U')
        {
            s[i] = s[i + 1] = '6';
            if (s.find(x) == string::npos)
                return "";
        }
    }
    return normalize(s);
}
int main()
{
    int m, n;
    cin >> m >> n;
    string start;
    for (int i = 0; i < m; ++i)
        start += char('0' + i);
    map<string, int> f;
    f[start] = 1;
    while (n--)
    {
        int i;
        char op;
        cin >> i >> op;
        map<string, int> g;
        for (const auto &[s, v] : f)
        {
            for (char t : string("XHU"))
            {
                if (op != '?' && op != t)
                    continue;
                string u = change(s, i - 1, t);
                if (u.empty())
                    continue;
                int &a = g[u];
                a += v;
                if (a >= mod)
                    a -= mod;
            }
        }
        f.swap(g);
    }
    string target;
    for (int i = 0; i < m; ++i)
    {
        int v;
        cin >> v;
        target += char('0' + v);
    }
    cout << f[normalize(target)] << "\n";
}
