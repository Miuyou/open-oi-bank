#include <bits/stdc++.h>
using namespace std;
int f[500010], last[500010];
int main()
{
    string s;
    int m;
    cin >> s >> m;
    int n = s.size();
    long long w = 1;
    for (int i = n - 1; i >= 0; --i)
    {
        f[i] = (f[i + 1] + w * (s[i] - '0')) % m;
        w = w * 10 % m;
    }
    int t = 1;
    last[f[0]] = t;
    for (int i = 1; i <= n; ++i)
    {
        if (last[f[i]] == t)
            ++t;
        last[f[i]] = t;
    }
    cout << t - 1;
}
