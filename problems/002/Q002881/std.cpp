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
    int n;
    string s, t;
    cin >> n >> s;
    for (int i = 2; i <= n; ++i)
    {
        cin >> t;
        int k = min(s.size(), t.size());
        vector<int> f = border(t + "#" + s.substr(s.size() - k));
        s += t.substr(f.back());
    }
    cout << s;
}
