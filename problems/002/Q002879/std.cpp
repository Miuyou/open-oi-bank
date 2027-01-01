#include <bits/stdc++.h>
using namespace std;
vector<int> border(const string &s)
{
    int n = s.size();
    vector<int> f(n + 1);
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && s[i] != s[j])
            j = f[j];
        if (s[i] == s[j])
            ++j;
        f[i + 1] = j;
    }
    return f;
}
int main()
{
    string s, p;
    cin >> s >> p;
    vector<int> f = border(p);
    int n = s.size(), m = p.size(), cnt = 0, pos = 0;
    for (int i = 1, j = 0; i < n + m; ++i)
    {
        char c = s[(i - 1) % n];
        while (j && p[j] != c)
            j = f[j];
        if (p[j] == c)
            ++j;
        if (j == m)
        {
            if (!cnt)
                pos = i - m + 1;
            ++cnt;
            j = f[j];
        }
    }
    cout << cnt << " " << pos;
}
