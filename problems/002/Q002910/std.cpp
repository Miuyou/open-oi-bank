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
int pos(const string &s)
{
    int n = s.size(), i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n)
    {
        char x = s[(i + k) % n], y = s[(j + k) % n];
        if (x == y)
        {
            k++;
            continue;
        }
        if (x > y)
        {
            i += k + 1;
            if (i == j)
                i++;
        }
        else
        {
            j += k + 1;
            if (i == j)
                j++;
        }
        k = 0;
    }
    return min(i, j);
}
map<string, int> cnt;
int main()
{
    int n;
    long long ans = 0;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        vector<int> f = border(s);
        int p = s.size() - f.back();
        if (s.size() % p == 0)
            s.resize(p);
        int i = pos(s);
        string t = s.substr(i) + s.substr(0, i);
        ans += cnt[t]++;
    }
    cout << ans;
}
