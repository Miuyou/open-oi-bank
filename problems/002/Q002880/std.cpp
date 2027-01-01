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
    string s;
    cin >> s;
    vector<int> f = border(s);
    for (int i = 1; i <= (int)s.size(); ++i)
    {
        int p = i - f[i];
        printf("%d %d\n", p, i % p ? 1 : i / p);
    }
}
